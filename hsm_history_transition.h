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

#ifndef HSM_HSM_HISTORY_TRANSITION_H
#define HSM_HSM_HISTORY_TRANSITION_H

#include <type_traits>

namespace hsm {
namespace internal_hsm {

template <typename CurrentState, typename HistoryState, typename TargetState>
class HsmHistoryTransition {
private:
    using StateMachineType  = typename CurrentState::StateMachineType;
    using CurrentSuperState = typename CurrentState::Super;
    static constexpr bool CurrentSuperStateSameAsOrSuperStateForHistoryState =
            std::is_base_of<CurrentSuperState, HistoryState>::value;
    using EntryStop = std::integral_constant<bool, CurrentSuperStateSameAsOrSuperStateForHistoryState>;

public:
    HsmHistoryTransition(StateMachineType& stateMachine)
        : stateMachine_(stateMachine)
    {
    }
    ~HsmHistoryTransition()
    {
        HsmHistoryTransition<TargetState, HistoryState, TargetState>::EntryActions(stateMachine_, std::false_type{});
        TargetState::Initial(stateMachine_);
    }

private:
    template <typename, typename, typename>
    friend class HsmHistoryTransition;
    static void EntryActions(StateMachineType&, std::true_type)
    {
    }
    static void EntryActions(StateMachineType& stateMachine, std::false_type)
    {
        HsmHistoryTransition<CurrentSuperState, HistoryState, TargetState>::EntryActions(stateMachine, EntryStop{});
        CurrentState::Entry(stateMachine);
    }

private:
    StateMachineType& stateMachine_;
};

} // internal_hsm namespace
} // hsm namespace

#endif // HSM_HSM_HISTORY_TRANSITION_H
