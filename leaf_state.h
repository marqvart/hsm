/*
 * Copyright (c) 2017 GreenWave Systems Inc.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
 * documentation files (the "Software"), to deal in the Software without restriction, including without limitation
 * the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software,
 * and to permit persons to whom the Software is furnished to do so, subject to the following conditions:
 *
 *   The above copyright notice and this permission notice shall be included in all copies or substantial portions
 *   of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO
 * THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
 * TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 *
 */

#ifndef HSM_LEAF_STATE_H
#define HSM_LEAF_STATE_H

#include "hsm_history_transition.h"
#include "hsm_local_transition.h"
#include "hsm_transition.h"
#include "hsm_transition_to_history.h"
#include <string>

namespace hsm {

class StateBase;

template <typename SuperState, typename State>
class LeafState : public SuperState {
public:
    using StateMachineType = typename SuperState::StateMachineType;
    using EventType        = typename SuperState::EventType;
    using Super            = SuperState;
    template <typename CurrentState, typename TargetState>
    using LocalTransition = internal_hsm::HsmLocalTransition<CurrentState, State, TargetState>;
    template <typename CurrentState, typename TargetState>
    using Transition = internal_hsm::HsmTransition<CurrentState, State, TargetState>;
    template <typename CurrentState, typename HistoryState>
    using TransitionToHistory = internal_hsm::HsmTransitionToHistory<CurrentState, State, HistoryState>;

public:
    virtual ~LeafState() = default;

    static const StateBase& instance()
    {
        return obj_;
    }

protected:
    template <typename CurrentState>
    void handleInSuperState(StateMachineType& stateMachine, const CurrentState& currentState, EventType&& event) const
    {
        SuperState::handle(stateMachine, currentState, std::move(event));
    }

private:
    virtual void handler(StateMachineType& stateMachine, EventType&& event) const final
    {
        const auto& state = static_cast<const State&>(*this);
        state.handle(stateMachine, state, std::move(event));
    }
    virtual const std::string& stateName() const final
    {
        return State::StateName();
    }
    template <typename, typename, typename>
    friend class internal_hsm::HsmLocalTransition;
    template <typename, typename, typename>
    friend class internal_hsm::HsmTransition;
    template <typename, typename, typename>
    friend class internal_hsm::HsmHistoryTransition;
    template <typename, typename, typename>
    friend class internal_hsm::HsmTransitionToHistory;
    template <typename>
    friend class InitialTransition;
    static void Initial(StateMachineType& stateMachine)
    {
        stateMachine.setState(obj_);
        SuperState::UpdateHistory(stateMachine, static_cast<const State&>(obj_));
    }
    static void Entry(StateMachineType& stateMachine)
    {
    }
    template <typename CurrentState>
    void handle(StateMachineType& stateMachine, const CurrentState& currentState, EventType&& event) const
    {
        handleInSuperState(stateMachine, currentState, std::move(event));
    }
    static void Exit(StateMachineType& stateMachine)
    {
    }
    static const std::string& StateName()
    {
        static const std::string EmptyName("<StateName not implemented>");
        return EmptyName;
    }

private:
    static const LeafState obj_;
};

template <typename SuperState, typename State>
const LeafState<SuperState, State> LeafState<SuperState, State>::obj_{};

} // hsm namespace

#endif // HSM_LEAF_STATE_H
