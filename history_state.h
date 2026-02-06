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

#ifndef HSM_HISTORY_STATE_H
#define HSM_HISTORY_STATE_H

#include "composite_state.h"

namespace hsm {

template <typename SuperState, typename State, unsigned uniqueStateId>
class HistoryState : public CompositeState<SuperState, State> {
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
    template <typename TargetState>
    using DefaultHistoryTransition          = internal_hsm::HsmHistoryTransition<State, State, TargetState>;
    static constexpr unsigned UniqueStateId = uniqueStateId;

protected:
    template <typename CurrentState>
    static void UpdateHistory(StateMachineType& stateMachine, const CurrentState& currentState)
    {
        stateMachine.setCurrentHistory(uniqueStateId, [&stateMachine]() {
            internal_hsm::HsmHistoryTransition<State, State, CurrentState> t(stateMachine);
        });
        SuperState::UpdateHistory(stateMachine, currentState);
    }

private:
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
    static void Initial(StateMachineType& stateMachine); // No implementation here. Needs to be implemented by derivee
    static void DefaultHistory(
            StateMachineType& stateMachine); // No implementation here. Needs to be implemented by derivee
};

} // hsm namespace

#endif // HSM_HISTORY_STATE_H
