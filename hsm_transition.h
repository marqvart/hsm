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

#ifndef HSM_HSM_TRANSITION_H
#define HSM_HSM_TRANSITION_H

#include <type_traits>

namespace hsm {
namespace internal_hsm {

template <typename CurrentState, typename SourceState, typename TargetState>
class HsmTransition {
private:
    using StateMachineType  = typename CurrentState::StateMachineType;
    using CurrentSuperState = typename CurrentState::Super;
    using TargetSuperState  = typename TargetState::Super;
    static constexpr bool CurrentSuperStateSameAsOrSuperStateForTargetSuperState =
            std::is_base_of<CurrentSuperState, TargetSuperState>::value;
    static constexpr bool CurrentSuperStateSameAsOrSuperStateForSourceState =
            std::is_base_of<CurrentSuperState, SourceState>::value;
    static constexpr bool CurrentStateSameAsOrSuperStateForSourceState =
            std::is_base_of<CurrentState, SourceState>::value;
    static constexpr bool SourceStateSameAsOrSuperStateForCurrentState =
            std::is_base_of<SourceState, CurrentState>::value;
    using ExitStop = std::integral_constant<bool,
                                            CurrentStateSameAsOrSuperStateForSourceState
                                                    && CurrentSuperStateSameAsOrSuperStateForTargetSuperState>;
    using EntryStop = std::integral_constant<bool,
                                             CurrentStateSameAsOrSuperStateForSourceState
                                                     || (CurrentSuperStateSameAsOrSuperStateForSourceState
                                                         && !SourceStateSameAsOrSuperStateForCurrentState)>;

public:
    HsmTransition(StateMachineType& stateMachine)
        : stateMachine_(stateMachine)
    {
        ExitActions(stateMachine_, std::false_type{});
    }
    ~HsmTransition()
    {
        HsmTransition<TargetState, SourceState, TargetState>::EntryActions(stateMachine_, std::false_type{});
        TargetState::Initial(stateMachine_);
    }

private:
    template <typename, typename, typename>
    friend class HsmTransition;
    static void ExitActions(StateMachineType&, std::true_type)
    {
    }
    static void ExitActions(StateMachineType& stateMachine, std::false_type)
    {
        CurrentState::Exit(stateMachine);
        HsmTransition<CurrentSuperState, SourceState, TargetState>::ExitActions(stateMachine, ExitStop{});
    }
    static void EntryActions(StateMachineType&, std::true_type)
    {
    }
    static void EntryActions(StateMachineType& stateMachine, std::false_type)
    {
        HsmTransition<CurrentSuperState, SourceState, TargetState>::EntryActions(stateMachine, EntryStop{});
        CurrentState::Entry(stateMachine);
    }

private:
    StateMachineType& stateMachine_;
};

} // internal_hsm namespace
} // hsm namespace

#endif // HSM_HSM_TRANSITION_H
