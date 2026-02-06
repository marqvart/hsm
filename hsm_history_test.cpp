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

#include "hsm.h"
#include "composite_state.h"
#include "direct_event_dispatcher.h"
#include "history_state.h"
#include "hsm_history_transition.h"
#include "hsm_transition_to_history.h"
#include "initial_transition.h"
#include "leaf_state.h"
#include "silent_state_reporter.h"
#include "top_state.h"
#include <gmock/gmock.h>

using namespace hsm;
using namespace std;
using namespace testing;

namespace {

enum class Event {
    a,
    b,
    c,
    d,
    e,
    f,
    g,
    h,
    t,
    u,
};

class TestHistoryHsmMock {
public:
    TestHistoryHsmMock();
    MOCK_METHOD0(HS0_init, void());
    MOCK_METHOD0(HS0_entry, void());
    MOCK_METHOD0(HS0_exit, void());
    MOCK_METHOD0(HS0_e_sig, void());
    MOCK_METHOD0(HS1_init, void());
    MOCK_METHOD0(HS1_entry, void());
    MOCK_METHOD0(HS1_exit, void());
    MOCK_METHOD0(HS1_a_sig, void());
    MOCK_METHOD0(HS1_b_sig, void());
    MOCK_METHOD0(HS1_c_sig, void());
    MOCK_METHOD0(HS1_d_sig, void());
    MOCK_METHOD0(HS1_f_sig, void());
    MOCK_METHOD0(HS11_entry, void());
    MOCK_METHOD0(HS11_exit, void());
    MOCK_METHOD0(HS11_g_sig, void());
    MOCK_METHOD0(HS11_h_sig, void());
    MOCK_METHOD0(HS11_t_sig, void());
    MOCK_METHOD0(HS2_init, void());
    MOCK_METHOD0(HS2_entry, void());
    MOCK_METHOD0(HS2_exit, void());
    MOCK_METHOD0(HS2_c_sig, void());
    MOCK_METHOD0(HS2_f_sig, void());
    MOCK_METHOD0(HS21_init, void());
    MOCK_METHOD0(HS21_entry, void());
    MOCK_METHOD0(HS21_exit, void());
    MOCK_METHOD0(HS21_b_sig, void());
    MOCK_METHOD0(HS21_h_sig, void());
    MOCK_METHOD0(HS211_entry, void());
    MOCK_METHOD0(HS211_exit, void());
    MOCK_METHOD0(HS211_d_sig, void());
    MOCK_METHOD0(HS211_g_sig, void());
    MOCK_METHOD0(HS211_t_sig, void());
    MOCK_METHOD0(HS211_u_sig, void());
    MOCK_METHOD0(HS212_entry, void());
    MOCK_METHOD0(HS212_exit, void());
    MOCK_METHOD0(HS212_u_sig, void());
};

class Top;

class HistoryHsm : public HSM<HistoryHsm, Top, Event> {
public:
    HistoryHsm(TestHistoryHsmMock& testHistoryHsmMock);

    virtual void setCurrentHistory(unsigned uniqueStateId, std::function<void()> historyTransition) override;
    virtual std::function<void()> lookupCurrentHistory(unsigned uniqueStateId) const override;

    void foo(int i)
    {
        foo_ = i;
    }
    int foo() const
    {
        return foo_;
    }
    TestHistoryHsmMock& testHistoryHsmMock() const
    {
        return testHistoryHsmMock_;
    }

private:
    int foo_;
    TestHistoryHsmMock& testHistoryHsmMock_;
    std::function<void()> historyTransition_;
};

class Top : public TopState<HistoryHsm, Event> {
public:
    static void Initial(HistoryHsm& stateMachine);
};

class HS0 : public CompositeState<Top, HS0> {
public:
    static void Initial(HistoryHsm& stateMachine);
    static void Entry(HistoryHsm& stateMachine);
    static void Exit(HistoryHsm& stateMachine);
    template <typename CurrentState>
    void handle(HistoryHsm& stateMachine, const CurrentState& currentState, Event&& event) const;
};

class HS1 : public CompositeState<HS0, HS1> {
public:
    static void Initial(HistoryHsm& stateMachine);
    static void Entry(HistoryHsm& stateMachine);
    static void Exit(HistoryHsm& stateMachine);
    template <typename CurrentState>
    void handle(HistoryHsm& stateMachine, const CurrentState& currentState, Event&& event) const;
};

class HS11 : public LeafState<HS1, HS11> {
public:
    static void Entry(HistoryHsm& stateMachine);
    static void Exit(HistoryHsm& stateMachine);
    template <typename CurrentState>
    void handle(HistoryHsm& stateMachine, const CurrentState& currentState, Event&& event) const;
    static const string& StateName();
};

class HS2 : public HistoryState<HS0, HS2, __LINE__> {
public:
    static void Initial(HistoryHsm& stateMachine);
    static void DefaultHistory(HistoryHsm& stateMachine);
    static void Entry(HistoryHsm& stateMachine);
    static void Exit(HistoryHsm& stateMachine);
    template <typename CurrentState>
    void handle(HistoryHsm& stateMachine, const CurrentState& currentState, Event&& event) const;
};

class HS21 : public CompositeState<HS2, HS21> {
public:
    static void Initial(HistoryHsm& stateMachine);
    static void Entry(HistoryHsm& stateMachine);
    static void Exit(HistoryHsm& stateMachine);
    template <typename CurrentState>
    void handle(HistoryHsm& stateMachine, const CurrentState& currentState, Event&& event) const;
};

class HS211 : public LeafState<HS21, HS211> {
public:
    static void Entry(HistoryHsm& stateMachine);
    static void Exit(HistoryHsm& stateMachine);
    template <typename CurrentState>
    void handle(HistoryHsm& stateMachine, const CurrentState& currentState, Event&& event) const;
    static const string& StateName();
};

class HS212 : public LeafState<HS21, HS212> {
public:
    static void Entry(HistoryHsm& stateMachine);
    static void Exit(HistoryHsm& stateMachine);
    template <typename CurrentState>
    void handle(HistoryHsm& stateMachine, const CurrentState& currentState, Event&& event) const;
    static const string& StateName();
};

// State Top
void Top::Initial(HistoryHsm& stateMachine)
{
    InitialTransition<HS0> i(stateMachine);
}

// State HS0
void HS0::Initial(HistoryHsm& stateMachine)
{
    InitialTransition<HS1> i(stateMachine);
    stateMachine.testHistoryHsmMock().HS0_init();
}

void HS0::Entry(HistoryHsm& stateMachine)
{
    stateMachine.testHistoryHsmMock().HS0_entry();
}

void HS0::Exit(HistoryHsm& stateMachine)
{
    stateMachine.testHistoryHsmMock().HS0_exit();
}

template <typename CurrentState>
void HS0::handle(HistoryHsm& stateMachine, const CurrentState& currentState, Event&& event) const
{
    switch (event) {
    case Event::e: {
        Transition<CurrentState, HS211> t(stateMachine);
        stateMachine.testHistoryHsmMock().HS0_e_sig();
        return;
    }
    default: break;
    }
    handleInSuperState(stateMachine, currentState, move(event));
}

// State HS1
void HS1::Initial(HistoryHsm& stateMachine)
{
    InitialTransition<HS11> i(stateMachine);
    stateMachine.testHistoryHsmMock().HS1_init();
}

void HS1::Entry(HistoryHsm& stateMachine)
{
    stateMachine.testHistoryHsmMock().HS1_entry();
}

void HS1::Exit(HistoryHsm& stateMachine)
{
    stateMachine.testHistoryHsmMock().HS1_exit();
}

template <typename CurrentState>
void HS1::handle(HistoryHsm& stateMachine, const CurrentState& currentState, Event&& event) const
{
    switch (event) {
    case Event::a: {
        Transition<CurrentState, HS1> t(stateMachine);
        stateMachine.testHistoryHsmMock().HS1_a_sig();
        return;
    }
    case Event::b: {
        Transition<CurrentState, HS11> t(stateMachine);
        stateMachine.testHistoryHsmMock().HS1_b_sig();
        return;
    }
    case Event::c: {
        Transition<CurrentState, HS2> t(stateMachine);
        stateMachine.testHistoryHsmMock().HS1_c_sig();
        return;
    }
    case Event::d: {
        Transition<CurrentState, HS0> t(stateMachine);
        stateMachine.testHistoryHsmMock().HS1_d_sig();
        return;
    }
    case Event::f: {
        Transition<CurrentState, HS211> t(stateMachine);
        stateMachine.testHistoryHsmMock().HS1_f_sig();
        return;
    }
    default: break;
    }
    handleInSuperState(stateMachine, currentState, move(event));
}

// State HS11
void HS11::Entry(HistoryHsm& stateMachine)
{
    stateMachine.testHistoryHsmMock().HS11_entry();
}

void HS11::Exit(HistoryHsm& stateMachine)
{
    stateMachine.testHistoryHsmMock().HS11_exit();
}

template <typename CurrentState>
void HS11::handle(HistoryHsm& stateMachine, const CurrentState& currentState, Event&& event) const
{
    switch (event) {
    case Event::g: {
        Transition<CurrentState, HS211> t(stateMachine);
        stateMachine.testHistoryHsmMock().HS11_g_sig();
        return;
    }
    case Event::h:
        if (stateMachine.foo()) {
            stateMachine.testHistoryHsmMock().HS11_h_sig();
            stateMachine.foo(0);
            return;
        }
        break;
    case Event::t: {
        TransitionToHistory<CurrentState, HS2> t(stateMachine);
        stateMachine.testHistoryHsmMock().HS11_t_sig();
        return;
    }
    default: break;
    }
    handleInSuperState(stateMachine, currentState, move(event));
}

const string& HS11::StateName()
{
    static const string Name("HS11");
    return Name;
}

// State HS2
void HS2::Initial(HistoryHsm& stateMachine)
{
    InitialTransition<HS21> i(stateMachine);
    stateMachine.testHistoryHsmMock().HS2_init();
}

void HS2::DefaultHistory(HistoryHsm& stateMachine)
{
    DefaultHistoryTransition<HS211> t(stateMachine);
}

void HS2::Entry(HistoryHsm& stateMachine)
{
    stateMachine.testHistoryHsmMock().HS2_entry();
}

void HS2::Exit(HistoryHsm& stateMachine)
{
    stateMachine.testHistoryHsmMock().HS2_exit();
}

template <typename CurrentState>
void HS2::handle(HistoryHsm& stateMachine, const CurrentState& currentState, Event&& event) const
{
    switch (event) {
    case Event::c: {
        Transition<CurrentState, HS1> t(stateMachine);
        stateMachine.testHistoryHsmMock().HS2_c_sig();
        return;
    }
    case Event::f: {
        Transition<CurrentState, HS11> t(stateMachine);
        stateMachine.testHistoryHsmMock().HS2_f_sig();
        return;
    }
    default: break;
    }
    handleInSuperState(stateMachine, currentState, move(event));
}

// State HS21
void HS21::Initial(HistoryHsm& stateMachine)
{
    InitialTransition<HS211> i(stateMachine);
    stateMachine.testHistoryHsmMock().HS21_init();
}

void HS21::Entry(HistoryHsm& stateMachine)
{
    stateMachine.testHistoryHsmMock().HS21_entry();
}

void HS21::Exit(HistoryHsm& stateMachine)
{
    stateMachine.testHistoryHsmMock().HS21_exit();
}

template <typename CurrentState>
void HS21::handle(HistoryHsm& stateMachine, const CurrentState& currentState, Event&& event) const
{
    switch (event) {
    case Event::b: {
        Transition<CurrentState, HS211> t(stateMachine);
        stateMachine.testHistoryHsmMock().HS21_b_sig();
        return;
    }
    case Event::h:
        if (!stateMachine.foo()) {
            Transition<CurrentState, HS21> t(stateMachine);
            stateMachine.testHistoryHsmMock().HS21_h_sig();
            stateMachine.foo(1);
            return;
        }
        break;
    default: break;
    }
    handleInSuperState(stateMachine, currentState, move(event));
}

// State HS211
void HS211::Entry(HistoryHsm& stateMachine)
{
    stateMachine.testHistoryHsmMock().HS211_entry();
    // setCurrentHistory to an empty (no-op) lambda to make sure the leaf state overwrites
    // (calls) the setCurrentHistory on the state machine.
    stateMachine.setCurrentHistory(HS2::UniqueStateId, []() {});
}

void HS211::Exit(HistoryHsm& stateMachine)
{
    stateMachine.testHistoryHsmMock().HS211_exit();
}

template <typename CurrentState>
void HS211::handle(HistoryHsm& stateMachine, const CurrentState& currentState, Event&& event) const
{
    switch (event) {
    case Event::d: {
        Transition<CurrentState, HS21> t(stateMachine);
        stateMachine.testHistoryHsmMock().HS211_d_sig();
        return;
    }
    case Event::g: {
        Transition<CurrentState, HS0> t(stateMachine);
        stateMachine.testHistoryHsmMock().HS211_g_sig();
        return;
    }
    case Event::t: {
        Transition<CurrentState, HS11> t(stateMachine);
        stateMachine.testHistoryHsmMock().HS211_t_sig();
        return;
    }
    case Event::u: {
        Transition<CurrentState, HS212> t(stateMachine);
        stateMachine.testHistoryHsmMock().HS211_u_sig();
        return;
    }
    default: break;
    }
    handleInSuperState(stateMachine, currentState, move(event));
}

const string& HS211::StateName()
{
    static const string Name("HS211");
    return Name;
}

// State HS212
void HS212::Entry(HistoryHsm& stateMachine)
{
    stateMachine.testHistoryHsmMock().HS212_entry();
}

void HS212::Exit(HistoryHsm& stateMachine)
{
    stateMachine.testHistoryHsmMock().HS212_exit();
}

template <typename CurrentState>
void HS212::handle(HistoryHsm& stateMachine, const CurrentState& currentState, Event&& event) const
{
    switch (event) {
    case Event::t: {
        Transition<CurrentState, HS11> t(stateMachine);
        stateMachine.testHistoryHsmMock().HS211_t_sig();
        return;
    }
    case Event::u: {
        TransitionToHistory<CurrentState, HS2> t(stateMachine);
        stateMachine.testHistoryHsmMock().HS212_u_sig();
        return;
    }
    default: break;
    }
    handleInSuperState(stateMachine, currentState, move(event));
}

const string& HS212::StateName()
{
    static const string Name("HS212");
    return Name;
}

HistoryHsm::HistoryHsm(TestHistoryHsmMock& testHistoryHsmMock)
    : foo_(0)
    , testHistoryHsmMock_(testHistoryHsmMock)
{
    initial();
}

void HistoryHsm::setCurrentHistory(unsigned uniqueStateId, std::function<void()> historyTransition)
{
    historyTransition_ = move(historyTransition);
}

std::function<void()> HistoryHsm::lookupCurrentHistory(unsigned uniqueStateId) const
{
    return historyTransition_;
}

TestHistoryHsmMock::TestHistoryHsmMock()
{
    InSequence s;
    EXPECT_CALL(*this, HS0_entry());
    EXPECT_CALL(*this, HS0_init());
    EXPECT_CALL(*this, HS1_entry());
    EXPECT_CALL(*this, HS1_init());
    EXPECT_CALL(*this, HS11_entry());
}

class TestHistoryHsm : public Test {
public:
    TestHistoryHsm();

    void gotoStateHS211();

public:
    TestHistoryHsmMock testHistoryHsmMock;
    HistoryHsm historyHsm;
};

TestHistoryHsm::TestHistoryHsm()
    : historyHsm(testHistoryHsmMock)
{
}

void TestHistoryHsm::gotoStateHS211()
{
    InSequence s;
    EXPECT_CALL(testHistoryHsmMock, HS11_exit());
    EXPECT_CALL(testHistoryHsmMock, HS1_exit());
    EXPECT_CALL(testHistoryHsmMock, HS11_g_sig());
    EXPECT_CALL(testHistoryHsmMock, HS2_entry());
    EXPECT_CALL(testHistoryHsmMock, HS21_entry());
    EXPECT_CALL(testHistoryHsmMock, HS211_entry());
    historyHsm.dispatch(Event::g);
    ASSERT_TRUE(historyHsm.isCurrentState(HS211::instance()));
}

TEST_F(TestHistoryHsm, a_sig)
{
    InSequence s;
    EXPECT_CALL(testHistoryHsmMock, HS11_exit());
    EXPECT_CALL(testHistoryHsmMock, HS1_exit());
    EXPECT_CALL(testHistoryHsmMock, HS1_a_sig());
    EXPECT_CALL(testHistoryHsmMock, HS1_entry());
    EXPECT_CALL(testHistoryHsmMock, HS1_init());
    EXPECT_CALL(testHistoryHsmMock, HS11_entry());
    historyHsm.dispatch(Event::a);
}

TEST_F(TestHistoryHsm, b_sig)
{
    InSequence s;
    EXPECT_CALL(testHistoryHsmMock, HS11_exit());
    EXPECT_CALL(testHistoryHsmMock, HS1_exit());
    EXPECT_CALL(testHistoryHsmMock, HS1_b_sig());
    EXPECT_CALL(testHistoryHsmMock, HS1_entry());
    EXPECT_CALL(testHistoryHsmMock, HS11_entry());
    historyHsm.dispatch(Event::b);
}

TEST_F(TestHistoryHsm, c_sig)
{
    InSequence s;
    EXPECT_CALL(testHistoryHsmMock, HS11_exit());
    EXPECT_CALL(testHistoryHsmMock, HS1_exit());
    EXPECT_CALL(testHistoryHsmMock, HS1_c_sig());
    EXPECT_CALL(testHistoryHsmMock, HS2_entry());
    EXPECT_CALL(testHistoryHsmMock, HS2_init());
    EXPECT_CALL(testHistoryHsmMock, HS21_entry());
    EXPECT_CALL(testHistoryHsmMock, HS21_init());
    EXPECT_CALL(testHistoryHsmMock, HS211_entry());
    historyHsm.dispatch(Event::c);
}

TEST_F(TestHistoryHsm, d_sig)
{
    InSequence s;
    EXPECT_CALL(testHistoryHsmMock, HS11_exit());
    EXPECT_CALL(testHistoryHsmMock, HS1_exit());
    EXPECT_CALL(testHistoryHsmMock, HS0_exit());
    EXPECT_CALL(testHistoryHsmMock, HS1_d_sig());
    EXPECT_CALL(testHistoryHsmMock, HS0_entry());
    EXPECT_CALL(testHistoryHsmMock, HS0_init());
    EXPECT_CALL(testHistoryHsmMock, HS1_entry());
    EXPECT_CALL(testHistoryHsmMock, HS1_init());
    EXPECT_CALL(testHistoryHsmMock, HS11_entry());
    historyHsm.dispatch(Event::d);
}

TEST_F(TestHistoryHsm, e_sig)
{
    InSequence s;
    EXPECT_CALL(testHistoryHsmMock, HS11_exit());
    EXPECT_CALL(testHistoryHsmMock, HS1_exit());
    EXPECT_CALL(testHistoryHsmMock, HS0_exit());
    EXPECT_CALL(testHistoryHsmMock, HS0_e_sig());
    EXPECT_CALL(testHistoryHsmMock, HS0_entry());
    EXPECT_CALL(testHistoryHsmMock, HS2_entry());
    EXPECT_CALL(testHistoryHsmMock, HS21_entry());
    EXPECT_CALL(testHistoryHsmMock, HS211_entry());
    historyHsm.dispatch(Event::e);
}

TEST_F(TestHistoryHsm, f_sig)
{
    InSequence s;
    EXPECT_CALL(testHistoryHsmMock, HS11_exit());
    EXPECT_CALL(testHistoryHsmMock, HS1_exit());
    EXPECT_CALL(testHistoryHsmMock, HS1_f_sig());
    EXPECT_CALL(testHistoryHsmMock, HS2_entry());
    EXPECT_CALL(testHistoryHsmMock, HS21_entry());
    EXPECT_CALL(testHistoryHsmMock, HS211_entry());
    historyHsm.dispatch(Event::f);
}

TEST_F(TestHistoryHsm, g_sig)
{
    gotoStateHS211();
}

TEST_F(TestHistoryHsm, h_sig)
{
    InSequence s;
    ASSERT_EQ(0, historyHsm.foo());
    historyHsm.dispatch(Event::h);
    Mock::VerifyAndClearExpectations(&testHistoryHsmMock);

    historyHsm.foo(1);
    EXPECT_CALL(testHistoryHsmMock, HS11_h_sig());
    historyHsm.dispatch(Event::h);
    EXPECT_EQ(0, historyHsm.foo());
}

TEST_F(TestHistoryHsm, t_sig)
{
    InSequence s;
    EXPECT_CALL(testHistoryHsmMock, HS11_exit());
    EXPECT_CALL(testHistoryHsmMock, HS1_exit());
    EXPECT_CALL(testHistoryHsmMock, HS11_t_sig());
    EXPECT_CALL(testHistoryHsmMock, HS2_entry());
    EXPECT_CALL(testHistoryHsmMock, HS21_entry());
    EXPECT_CALL(testHistoryHsmMock, HS211_entry());
    historyHsm.dispatch(Event::t);
}

TEST_F(TestHistoryHsm, HS211_a_sig)
{
    gotoStateHS211();
    InSequence s;
    historyHsm.dispatch(Event::a);
}

TEST_F(TestHistoryHsm, HS211_b_sig)
{
    gotoStateHS211();
    InSequence s;
    EXPECT_CALL(testHistoryHsmMock, HS211_exit());
    EXPECT_CALL(testHistoryHsmMock, HS21_exit());
    EXPECT_CALL(testHistoryHsmMock, HS21_b_sig());
    EXPECT_CALL(testHistoryHsmMock, HS21_entry());
    EXPECT_CALL(testHistoryHsmMock, HS211_entry());
    historyHsm.dispatch(Event::b);
}

TEST_F(TestHistoryHsm, HS211_c_sig)
{
    gotoStateHS211();
    InSequence s;
    EXPECT_CALL(testHistoryHsmMock, HS211_exit());
    EXPECT_CALL(testHistoryHsmMock, HS21_exit());
    EXPECT_CALL(testHistoryHsmMock, HS2_exit());
    EXPECT_CALL(testHistoryHsmMock, HS2_c_sig());
    EXPECT_CALL(testHistoryHsmMock, HS1_entry());
    EXPECT_CALL(testHistoryHsmMock, HS1_init());
    EXPECT_CALL(testHistoryHsmMock, HS11_entry());
    historyHsm.dispatch(Event::c);
}

TEST_F(TestHistoryHsm, HS211_d_sig)
{
    gotoStateHS211();
    InSequence s;
    EXPECT_CALL(testHistoryHsmMock, HS211_exit());
    EXPECT_CALL(testHistoryHsmMock, HS21_exit());
    EXPECT_CALL(testHistoryHsmMock, HS211_d_sig());
    EXPECT_CALL(testHistoryHsmMock, HS21_entry());
    EXPECT_CALL(testHistoryHsmMock, HS21_init());
    EXPECT_CALL(testHistoryHsmMock, HS211_entry());
    historyHsm.dispatch(Event::d);
}

TEST_F(TestHistoryHsm, HS211_e_sig)
{
    gotoStateHS211();
    InSequence s;
    EXPECT_CALL(testHistoryHsmMock, HS211_exit());
    EXPECT_CALL(testHistoryHsmMock, HS21_exit());
    EXPECT_CALL(testHistoryHsmMock, HS2_exit());
    EXPECT_CALL(testHistoryHsmMock, HS0_exit());
    EXPECT_CALL(testHistoryHsmMock, HS0_e_sig());
    EXPECT_CALL(testHistoryHsmMock, HS0_entry());
    EXPECT_CALL(testHistoryHsmMock, HS2_entry());
    EXPECT_CALL(testHistoryHsmMock, HS21_entry());
    EXPECT_CALL(testHistoryHsmMock, HS211_entry());
    historyHsm.dispatch(Event::e);
}

TEST_F(TestHistoryHsm, HS211_f_sig)
{
    gotoStateHS211();
    InSequence s;
    EXPECT_CALL(testHistoryHsmMock, HS211_exit());
    EXPECT_CALL(testHistoryHsmMock, HS21_exit());
    EXPECT_CALL(testHistoryHsmMock, HS2_exit());
    EXPECT_CALL(testHistoryHsmMock, HS2_f_sig());
    EXPECT_CALL(testHistoryHsmMock, HS1_entry());
    EXPECT_CALL(testHistoryHsmMock, HS11_entry());
    historyHsm.dispatch(Event::f);
}

TEST_F(TestHistoryHsm, HS211_g_sig)
{
    gotoStateHS211();
    InSequence s;
    EXPECT_CALL(testHistoryHsmMock, HS211_exit());
    EXPECT_CALL(testHistoryHsmMock, HS21_exit());
    EXPECT_CALL(testHistoryHsmMock, HS2_exit());
    EXPECT_CALL(testHistoryHsmMock, HS0_exit());
    EXPECT_CALL(testHistoryHsmMock, HS211_g_sig());
    EXPECT_CALL(testHistoryHsmMock, HS0_entry());
    EXPECT_CALL(testHistoryHsmMock, HS0_init());
    EXPECT_CALL(testHistoryHsmMock, HS1_entry());
    EXPECT_CALL(testHistoryHsmMock, HS1_init());
    EXPECT_CALL(testHistoryHsmMock, HS11_entry());
    historyHsm.dispatch(Event::g);
}

TEST_F(TestHistoryHsm, HS211_h_sig)
{
    gotoStateHS211();
    InSequence s;
    ASSERT_EQ(0, historyHsm.foo());
    EXPECT_CALL(testHistoryHsmMock, HS211_exit());
    EXPECT_CALL(testHistoryHsmMock, HS21_exit());
    EXPECT_CALL(testHistoryHsmMock, HS21_h_sig());
    EXPECT_CALL(testHistoryHsmMock, HS21_entry());
    EXPECT_CALL(testHistoryHsmMock, HS21_init());
    EXPECT_CALL(testHistoryHsmMock, HS211_entry());
    historyHsm.dispatch(Event::h);
    Mock::VerifyAndClearExpectations(&testHistoryHsmMock);

    ASSERT_EQ(1, historyHsm.foo());
    historyHsm.dispatch(Event::h);
}

TEST_F(TestHistoryHsm, HS211_t_sig_HS11_t_sig)
{
    gotoStateHS211();
    InSequence s;
    EXPECT_CALL(testHistoryHsmMock, HS211_exit());
    EXPECT_CALL(testHistoryHsmMock, HS21_exit());
    EXPECT_CALL(testHistoryHsmMock, HS2_exit());
    EXPECT_CALL(testHistoryHsmMock, HS211_t_sig());
    EXPECT_CALL(testHistoryHsmMock, HS1_entry());
    EXPECT_CALL(testHistoryHsmMock, HS11_entry());
    historyHsm.dispatch(Event::t);
    Mock::VerifyAndClearExpectations(&testHistoryHsmMock);

    EXPECT_CALL(testHistoryHsmMock, HS11_exit());
    EXPECT_CALL(testHistoryHsmMock, HS1_exit());
    EXPECT_CALL(testHistoryHsmMock, HS11_t_sig());
    EXPECT_CALL(testHistoryHsmMock, HS2_entry());
    EXPECT_CALL(testHistoryHsmMock, HS21_entry());
    EXPECT_CALL(testHistoryHsmMock, HS211_entry());
    historyHsm.dispatch(Event::t);
}

TEST_F(TestHistoryHsm, HS211_u_sig_HS212_t_sig_HS11_t_sig_HS212_u_sig)
{
    gotoStateHS211();
    InSequence s;
    EXPECT_CALL(testHistoryHsmMock, HS211_exit());
    EXPECT_CALL(testHistoryHsmMock, HS211_u_sig());
    EXPECT_CALL(testHistoryHsmMock, HS212_entry());
    historyHsm.dispatch(Event::u);
    Mock::VerifyAndClearExpectations(&testHistoryHsmMock);

    EXPECT_CALL(testHistoryHsmMock, HS212_exit());
    EXPECT_CALL(testHistoryHsmMock, HS21_exit());
    EXPECT_CALL(testHistoryHsmMock, HS2_exit());
    EXPECT_CALL(testHistoryHsmMock, HS211_t_sig());
    EXPECT_CALL(testHistoryHsmMock, HS1_entry());
    EXPECT_CALL(testHistoryHsmMock, HS11_entry());
    historyHsm.dispatch(Event::t);
    Mock::VerifyAndClearExpectations(&testHistoryHsmMock);

    EXPECT_CALL(testHistoryHsmMock, HS11_exit());
    EXPECT_CALL(testHistoryHsmMock, HS1_exit());
    EXPECT_CALL(testHistoryHsmMock, HS11_t_sig());
    EXPECT_CALL(testHistoryHsmMock, HS2_entry());
    EXPECT_CALL(testHistoryHsmMock, HS21_entry());
    EXPECT_CALL(testHistoryHsmMock, HS212_entry());
    historyHsm.dispatch(Event::t);
    Mock::VerifyAndClearExpectations(&testHistoryHsmMock);

    EXPECT_CALL(testHistoryHsmMock, HS212_exit());
    EXPECT_CALL(testHistoryHsmMock, HS21_exit());
    EXPECT_CALL(testHistoryHsmMock, HS2_exit());
    EXPECT_CALL(testHistoryHsmMock, HS212_u_sig());
    EXPECT_CALL(testHistoryHsmMock, HS2_entry());
    EXPECT_CALL(testHistoryHsmMock, HS21_entry());
    EXPECT_CALL(testHistoryHsmMock, HS212_entry());
    historyHsm.dispatch(Event::u);
}

} // unnamed namespace
