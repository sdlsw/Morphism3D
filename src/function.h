#pragma once

#include "expression/all.h"
#include "status.h"
#include "temporal.h"

#include <span>

namespace g3d {
namespace function::detail {
Logger& logger();
}

template<size_t IN_DIMS, size_t OUT_DIMS>
class Function {
private:
	void handleVariableChanged(const VariableChangedEvent& event) {
		for (size_t i = 0; i < OUT_DIMS; i++) {
			if (_programs[i]->hasGlobalVar(event.c)) _updated.set();
		}
	}

	CompoundMethodEventHandler<Function,
		VariableChangedEvent
	> _eventHandlers { this,
		std::mem_fn(&Function::handleVariableChanged)
	};

	ParserSymbolRegistry _symbolRegistry;
	VariableLocalMap<real> _localMap;
	VariableStore* _vars;

	std::array<float, IN_DIMS> _inputVars;
	std::array<std::unique_ptr<INode<real>>, OUT_DIMS> _programs;

	Flag _updated;
public:
	Function(VariableStore& vars, std::span<const char, IN_DIMS> inputVars)
	: _vars { &vars }
	{
		_eventHandlers.addToRouter(vars.eventRouter());

		// Use local variables to speed up manipulation of the rapidly
		// changing input variables. This also means that the input
		// variables won't mangle the variable store.
		for (size_t i = 0; i < IN_DIMS; i++) {
			_localMap.setLocal(inputVars[i], &_inputVars[i]);
		}

		// Initialize programs to dummies that always evaluate
		// to zero, so that the unique_ptrs are never null.
		for (auto& program : _programs) {
			program = zeroProgram<real>();
		}
	}

	Function(Function&& other)
	: _eventHandlers { std::move(other._eventHandlers) },
	  _symbolRegistry { std::move(other._symbolRegistry) },
	  _localMap { std::move(other._localMap) },
	  _vars { other._vars },
	  _inputVars { std::move(other._inputVars) },
	  _programs { std::move(other._programs) }
	{
		_eventHandlers.updateThis(this);
	}

	Flag& updated() { return _updated; }
	auto& vars() { return _vars; }

	std::array<float, OUT_DIMS> eval(std::span<const float, IN_DIMS> inputs) {
		for (size_t i = 0; i < IN_DIMS; i++) {
			_inputVars[i] = inputs[i];
		}

		std::array<float, OUT_DIMS> out;
		for (size_t j = 0; j < OUT_DIMS; j++) {
			out[j] = _programs[j]->eval();
		}

		return out;
	}

	void updateExpression(size_t n, const std::string& expression) {
		auto& logger = function::detail::logger();

		logger.info("Updating expression #{} to \"{}\"...", n, expression);

		try {
			_programs[n] = compileExpression(
				*_vars,
				_localMap,
				expression
			);
			_updated.set();

			logger.info("Success.");

			_vars->eventRouter().routeEvent(StatusMessageEvent::clear());
		} catch (const std::exception& e) {
			logger.warning("Failed! Reason: {}", e.what());

			_vars->eventRouter().routeEvent(StatusMessageEvent(
				std::format("Expression parse failure: {}", e.what())
			));
		}
	}
};
}
