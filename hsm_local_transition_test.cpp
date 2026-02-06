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
#include "hsm_local_transition.h"
#include "initial_transition.h"
#include "leaf_state.h"
#include "queued_event_dispatcher.h"
#include "top_state.h"
#include <gmock/gmock.h>
#include <memory>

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
    i,
};

class TestHsmMock {
public:
    TestHsmMock();
    MOCK_METHOD0(S0_init, void());
    MOCK_METHOD0(S0_entry, void());
    MOCK_METHOD0(S0_exit, void());
    MOCK_METHOD0(S0_e_sig, void());
    MOCK_METHOD0(S0_i_sig, void());
    MOCK_METHOD0(S1_init, void());
    MOCK_METHOD0(S1_entry, void());
    MOCK_METHOD0(S1_exit, void());
    MOCK_METHOD0(S1_a_sig, void());
    MOCK_METHOD0(S1_b_sig, void());
    MOCK_METHOD0(S1_c_sig, void());
    MOCK_METHOD0(S1_d_sig, void());
    MOCK_METHOD0(S1_f_sig, void());
    MOCK_METHOD0(S11_entry, void());
    MOCK_METHOD0(S11_exit, void());
    MOCK_METHOD0(S11_g_sig, void());
    MOCK_METHOD0(S11_h_sig, void());
    MOCK_METHOD0(S2_init, void());
    MOCK_METHOD0(S2_entry, void());
    MOCK_METHOD0(S2_exit, void());
    MOCK_METHOD0(S2_c_sig, void());
    MOCK_METHOD0(S2_f_sig, void());
    MOCK_METHOD0(S21_init, void());
    MOCK_METHOD0(S21_entry, void());
    MOCK_METHOD0(S21_exit, void());
    MOCK_METHOD0(S21_b_sig, void());
    MOCK_METHOD0(S21_h_sig, void());
    MOCK_METHOD0(S211_entry, void());
    MOCK_METHOD0(S211_exit, void());
    MOCK_METHOD0(S211_d_sig, void());
    MOCK_METHOD0(S211_g_sig, void());
    MOCK_METHOD0(S3_entry, void());
    MOCK_METHOD0(S3_exit, void());
    MOCK_METHOD0(S3_a_sig, void());
    MOCK_METHOD0(S3_b_sig, void());
    MOCK_METHOD0(S4_entry, void());
    MOCK_METHOD2(stateChange, void(const string& oldState, const string& newState));
    MOCK_METHOD2(dispatch, void(const Event&, const function<void(ostream&)>&));
};

class TestStateReporter {
public:
    TestStateReporter(TestHsmMock& testHsmMock);
    void operator()(const hsm::StateBase& state, const function<void(ostream&)>&);
    template <typename E>
    void dispatch(const E&, const function<void(ostream&)>&);
    const string& currentStateName() const;

private:
    TestHsmMock& testHsmMock_;
    const hsm::StateBase* currentState_;
    static const string NoState;
};

TestStateReporter::TestStateReporter(TestHsmMock& testHsmMock)
    : testHsmMock_(testHsmMock)
    , currentState_(nullptr)
{
}

void TestStateReporter::operator()(const hsm::StateBase& state, const function<void(ostream&)>&)
{
    testHsmMock_.stateChange(currentStateName(), state.stateName());
    currentState_ = &state;
}

template <typename E>
inline void TestStateReporter::dispatch(const E& e, const function<void(ostream&)>& outputContextInfo)
{
    testHsmMock_.dispatch(e, outputContextInfo);
}

const string& TestStateReporter::currentStateName() const
{
    return (currentState_ ? currentState_->stateName() : NoState);
}

const string TestStateReporter::NoState("<No State>");

class Top;

class ExampleHsm : public HSM<ExampleHsm, Top, Event, TestStateReporter> {
public:
    ExampleHsm(TestStateReporter&& testStateReporter, TestHsmMock& testHsmMock);

    void foo(int i)
    {
        foo_ = i;
    }
    int foo() const
    {
        return foo_;
    }
    TestHsmMock& testHsmMock() const
    {
        return testHsmMock_;
    }

private:
    int foo_;
    TestHsmMock& testHsmMock_;
};

class Top : public hsm::TopState<ExampleHsm, Event> {
public:
    static void Initial(ExampleHsm& stateMachine);
};

class S0 : public CompositeState<Top, S0> {
public:
    static void Initial(ExampleHsm& stateMachine);
    static void Entry(ExampleHsm& stateMachine);
    static void Exit(ExampleHsm& stateMachine);
    template <typename CurrentState>
    void handle(ExampleHsm& stateMachine, const CurrentState& currentState, Event&& event) const;
};

class S1 : public CompositeState<S0, S1> {
public:
    static void Initial(ExampleHsm& stateMachine);
    static void Entry(ExampleHsm& stateMachine);
    static void Exit(ExampleHsm& stateMachine);
    template <typename CurrentState>
    void handle(ExampleHsm& stateMachine, const CurrentState& currentState, Event&& event) const;
};

class S11 : public LeafState<S1, S11> {
public:
    static void Entry(ExampleHsm& stateMachine);
    static void Exit(ExampleHsm& stateMachine);
    template <typename CurrentState>
    void handle(ExampleHsm& stateMachine, const CurrentState& currentState, Event&& event) const;
    static const string& StateName();
};

class S2 : public CompositeState<S0, S2> {
public:
    static void Initial(ExampleHsm& stateMachine);
    static void Entry(ExampleHsm& stateMachine);
    static void Exit(ExampleHsm& stateMachine);
    template <typename CurrentState>
    void handle(ExampleHsm& stateMachine, const CurrentState& currentState, Event&& event) const;
};

class S21 : public CompositeState<S2, S21> {
public:
    static void Initial(ExampleHsm& stateMachine);
    static void Entry(ExampleHsm& stateMachine);
    static void Exit(ExampleHsm& stateMachine);
    template <typename CurrentState>
    void handle(ExampleHsm& stateMachine, const CurrentState& currentState, Event&& event) const;
};

class S211 : public LeafState<S21, S211> {
public:
    static void Entry(ExampleHsm& stateMachine);
    static void Exit(ExampleHsm& stateMachine);
    template <typename CurrentState>
    void handle(ExampleHsm& stateMachine, const CurrentState& currentState, Event&& event) const;
    static const string& StateName();
};

class S3 : public LeafState<Top, S3> {
public:
    static void Entry(ExampleHsm& stateMachine);
    static void Exit(ExampleHsm& stateMachine);
    template <typename CurrentState>
    void handle(ExampleHsm& stateMachine, const CurrentState& currentState, Event&& event) const;
    static const string& StateName();
};

class S4 : public LeafState<Top, S4> {
public:
    static void Entry(ExampleHsm& stateMachine);
    static const string& StateName();
};

// State Top
void Top::Initial(ExampleHsm& stateMachine)
{
    InitialTransition<S0> i(stateMachine);
}

// State S0
void S0::Initial(ExampleHsm& stateMachine)
{
    InitialTransition<S1> i(stateMachine);
    stateMachine.testHsmMock().S0_init();
}

void S0::Entry(ExampleHsm& stateMachine)
{
    stateMachine.testHsmMock().S0_entry();
}

void S0::Exit(ExampleHsm& stateMachine)
{
    stateMachine.testHsmMock().S0_exit();
}

template <typename CurrentState>
void S0::handle(ExampleHsm& stateMachine, const CurrentState& currentState, Event&& event) const
{
    switch (event) {
    case Event::e: {
        LocalTransition<CurrentState, S211> t(stateMachine);
        stateMachine.testHsmMock().S0_e_sig();
        return;
    }
    case Event::i: {
        LocalTransition<CurrentState, S3> t(stateMachine);
        stateMachine.testHsmMock().S0_i_sig();
        return;
    }
    default: break;
    }
    handleInSuperState(stateMachine, currentState, move(event));
}

// State S1
void S1::Initial(ExampleHsm& stateMachine)
{
    InitialTransition<S11> i(stateMachine);
    stateMachine.testHsmMock().S1_init();
}

void S1::Entry(ExampleHsm& stateMachine)
{
    stateMachine.testHsmMock().S1_entry();
}

void S1::Exit(ExampleHsm& stateMachine)
{
    stateMachine.testHsmMock().S1_exit();
}

template <typename CurrentState>
void S1::handle(ExampleHsm& stateMachine, const CurrentState& currentState, Event&& event) const
{
    switch (event) {
    case Event::a: {
        LocalTransition<CurrentState, S1> t(stateMachine);
        stateMachine.testHsmMock().S1_a_sig();
        return;
    }
    case Event::b: {
        LocalTransition<CurrentState, S11> t(stateMachine);
        stateMachine.testHsmMock().S1_b_sig();
        return;
    }
    case Event::c: {
        LocalTransition<CurrentState, S2> t(stateMachine);
        stateMachine.testHsmMock().S1_c_sig();
        return;
    }
    case Event::d: {
        LocalTransition<CurrentState, S0> t(stateMachine);
        stateMachine.testHsmMock().S1_d_sig();
        return;
    }
    case Event::f: {
        LocalTransition<CurrentState, S211> t(stateMachine);
        stateMachine.testHsmMock().S1_f_sig();
        return;
    }
    default: break;
    }
    handleInSuperState(stateMachine, currentState, move(event));
}

// State S11
void S11::Entry(ExampleHsm& stateMachine)
{
    stateMachine.testHsmMock().S11_entry();
}

void S11::Exit(ExampleHsm& stateMachine)
{
    stateMachine.testHsmMock().S11_exit();
}

template <typename CurrentState>
void S11::handle(ExampleHsm& stateMachine, const CurrentState& currentState, Event&& event) const
{
    switch (event) {
    case Event::g: {
        LocalTransition<CurrentState, S211> t(stateMachine);
        stateMachine.testHsmMock().S11_g_sig();
        return;
    }
    case Event::h:
        if (stateMachine.foo()) {
            stateMachine.testHsmMock().S11_h_sig();
            stateMachine.foo(0);
            return;
        }
        break;
    default: break;
    }
    handleInSuperState(stateMachine, currentState, move(event));
}

const string& S11::StateName()
{
    static const string Name("S11");
    return Name;
}

// State S2
void S2::Initial(ExampleHsm& stateMachine)
{
    InitialTransition<S21> i(stateMachine);
    stateMachine.testHsmMock().S2_init();
}

void S2::Entry(ExampleHsm& stateMachine)
{
    stateMachine.testHsmMock().S2_entry();
}

void S2::Exit(ExampleHsm& stateMachine)
{
    stateMachine.testHsmMock().S2_exit();
}

template <typename CurrentState>
void S2::handle(ExampleHsm& stateMachine, const CurrentState& currentState, Event&& event) const
{
    switch (event) {
    case Event::c: {
        LocalTransition<CurrentState, S1> t(stateMachine);
        stateMachine.testHsmMock().S2_c_sig();
        return;
    }
    case Event::f: {
        LocalTransition<CurrentState, S11> t(stateMachine);
        stateMachine.testHsmMock().S2_f_sig();
        return;
    }
    default: break;
    }
    handleInSuperState(stateMachine, currentState, move(event));
}

// State S21
void S21::Initial(ExampleHsm& stateMachine)
{
    InitialTransition<S211> i(stateMachine);
    stateMachine.testHsmMock().S21_init();
}

void S21::Entry(ExampleHsm& stateMachine)
{
    stateMachine.testHsmMock().S21_entry();
}

void S21::Exit(ExampleHsm& stateMachine)
{
    stateMachine.testHsmMock().S21_exit();
}

template <typename CurrentState>
void S21::handle(ExampleHsm& stateMachine, const CurrentState& currentState, Event&& event) const
{
    switch (event) {
    case Event::b: {
        LocalTransition<CurrentState, S211> t(stateMachine);
        stateMachine.testHsmMock().S21_b_sig();
        return;
    }
    case Event::h:
        if (!stateMachine.foo()) {
            LocalTransition<CurrentState, S21> t(stateMachine);
            stateMachine.testHsmMock().S21_h_sig();
            stateMachine.foo(1);
            return;
        }
        break;
    default: break;
    }
    handleInSuperState(stateMachine, currentState, move(event));
}

// State S211
void S211::Entry(ExampleHsm& stateMachine)
{
    stateMachine.testHsmMock().S211_entry();
}

void S211::Exit(ExampleHsm& stateMachine)
{
    stateMachine.testHsmMock().S211_exit();
}

template <typename CurrentState>
void S211::handle(ExampleHsm& stateMachine, const CurrentState& currentState, Event&& event) const
{
    switch (event) {
    case Event::d: {
        LocalTransition<CurrentState, S21> t(stateMachine);
        stateMachine.testHsmMock().S211_d_sig();
        return;
    }
    case Event::g: {
        LocalTransition<CurrentState, S0> t(stateMachine);
        stateMachine.testHsmMock().S211_g_sig();
        return;
    }
    default: break;
    }
    handleInSuperState(stateMachine, currentState, move(event));
}

const string& S211::StateName()
{
    static const string Name("S211");
    return Name;
}

// State S3
void S3::Entry(ExampleHsm& stateMachine)
{
    stateMachine.testHsmMock().S3_entry();
}

void S3::Exit(ExampleHsm& stateMachine)
{
    stateMachine.testHsmMock().S3_exit();
}

template <typename CurrentState>
void S3::handle(ExampleHsm& stateMachine, const CurrentState& currentState, Event&& event) const
{
    switch (event) {
    case Event::a: {
        LocalTransition<CurrentState, S4> t(stateMachine);
        stateMachine.testHsmMock().S3_a_sig();
        return;
    }
    case Event::b: {
        LocalTransition<CurrentState, S3> t(stateMachine);
        stateMachine.testHsmMock().S3_b_sig();
        return;
    }
    default: break;
    }
    handleInSuperState(stateMachine, currentState, move(event));
}

const string& S3::StateName()
{
    static const string Name("S3");
    return Name;
}

// State S4
void S4::Entry(ExampleHsm& stateMachine)
{
    stateMachine.testHsmMock().S4_entry();
}

const string& S4::StateName()
{
    static const string Name("S4");
    return Name;
}

ExampleHsm::ExampleHsm(TestStateReporter&& testStateReporter, TestHsmMock& testHsmMock)
    : Base(move(testStateReporter))
    , foo_(0)
    , testHsmMock_(testHsmMock)
{
    EXPECT_EQ("<No State>", currentStateName());
    initial();
}

TestHsmMock::TestHsmMock()
{
    InSequence s;
    EXPECT_CALL(*this, S0_entry());
    EXPECT_CALL(*this, S0_init());
    EXPECT_CALL(*this, S1_entry());
    EXPECT_CALL(*this, S1_init());
    EXPECT_CALL(*this, S11_entry());
    EXPECT_CALL(*this, stateChange("<No State>", "S11"));
}

class HsmLocalTransitionTest : public Test {
public:
    HsmLocalTransitionTest();

    void gotoStateS211();
    void gotoStateS3();

public:
    StrictMock<TestHsmMock> testHsmMock;
    ExampleHsm exampleHsm;
};

HsmLocalTransitionTest::HsmLocalTransitionTest()
    : exampleHsm(TestStateReporter(testHsmMock), testHsmMock)
{
}

void HsmLocalTransitionTest::gotoStateS211()
{
    InSequence s;
    EXPECT_CALL(testHsmMock, dispatch(Event::g, _));
    EXPECT_CALL(testHsmMock, S11_exit());
    EXPECT_CALL(testHsmMock, S1_exit());
    EXPECT_CALL(testHsmMock, S11_g_sig());
    EXPECT_CALL(testHsmMock, S2_entry());
    EXPECT_CALL(testHsmMock, S21_entry());
    EXPECT_CALL(testHsmMock, S211_entry());
    EXPECT_CALL(testHsmMock, stateChange("S11", "S211"));
    exampleHsm.dispatch(Event::g);
    ASSERT_TRUE(exampleHsm.isCurrentState(S211::instance()));
}

void HsmLocalTransitionTest::gotoStateS3()
{
    InSequence s;
    EXPECT_CALL(testHsmMock, dispatch(Event::i, _));
    EXPECT_CALL(testHsmMock, S11_exit());
    EXPECT_CALL(testHsmMock, S1_exit());
    EXPECT_CALL(testHsmMock, S0_exit());
    EXPECT_CALL(testHsmMock, S0_i_sig());
    EXPECT_CALL(testHsmMock, S3_entry());
    EXPECT_CALL(testHsmMock, stateChange("S11", "S3"));
    exampleHsm.dispatch(Event::i);
    ASSERT_TRUE(exampleHsm.isCurrentState(S3::instance()));
}

TEST_F(HsmLocalTransitionTest, a_sig)
{
    InSequence s;
    EXPECT_CALL(testHsmMock, dispatch(Event::a, _));
    EXPECT_CALL(testHsmMock, S11_exit());
    EXPECT_CALL(testHsmMock, S1_a_sig());
    EXPECT_CALL(testHsmMock, S1_init());
    EXPECT_CALL(testHsmMock, S11_entry());
    EXPECT_CALL(testHsmMock, stateChange("S11", "S11"));
    exampleHsm.dispatch(Event::a);
}
TEST_F(HsmLocalTransitionTest, b_sig)
{
    InSequence s;
    EXPECT_CALL(testHsmMock, dispatch(Event::b, _));
    EXPECT_CALL(testHsmMock, S11_exit());
    EXPECT_CALL(testHsmMock, S1_b_sig());
    EXPECT_CALL(testHsmMock, S11_entry());
    EXPECT_CALL(testHsmMock, stateChange("S11", "S11"));
    exampleHsm.dispatch(Event::b);
}

TEST_F(HsmLocalTransitionTest, c_sig)
{
    InSequence s;
    EXPECT_CALL(testHsmMock, dispatch(Event::c, _));
    EXPECT_CALL(testHsmMock, S11_exit());
    EXPECT_CALL(testHsmMock, S1_exit());
    EXPECT_CALL(testHsmMock, S1_c_sig());
    EXPECT_CALL(testHsmMock, S2_entry());
    EXPECT_CALL(testHsmMock, S2_init());
    EXPECT_CALL(testHsmMock, S21_entry());
    EXPECT_CALL(testHsmMock, S21_init());
    EXPECT_CALL(testHsmMock, S211_entry());
    EXPECT_CALL(testHsmMock, stateChange("S11", "S211"));
    exampleHsm.dispatch(Event::c);
}

TEST_F(HsmLocalTransitionTest, d_sig)
{
    InSequence s;
    EXPECT_CALL(testHsmMock, dispatch(Event::d, _));
    EXPECT_CALL(testHsmMock, S11_exit());
    EXPECT_CALL(testHsmMock, S1_exit());
    EXPECT_CALL(testHsmMock, S1_d_sig());
    EXPECT_CALL(testHsmMock, S0_init());
    EXPECT_CALL(testHsmMock, S1_entry());
    EXPECT_CALL(testHsmMock, S1_init());
    EXPECT_CALL(testHsmMock, S11_entry());
    EXPECT_CALL(testHsmMock, stateChange("S11", "S11"));
    exampleHsm.dispatch(Event::d);
}

TEST_F(HsmLocalTransitionTest, e_sig)
{
    InSequence s;
    EXPECT_CALL(testHsmMock, dispatch(Event::e, _));
    EXPECT_CALL(testHsmMock, S11_exit());
    EXPECT_CALL(testHsmMock, S1_exit());
    EXPECT_CALL(testHsmMock, S0_e_sig());
    EXPECT_CALL(testHsmMock, S2_entry());
    EXPECT_CALL(testHsmMock, S21_entry());
    EXPECT_CALL(testHsmMock, S211_entry());
    EXPECT_CALL(testHsmMock, stateChange("S11", "S211"));
    exampleHsm.dispatch(Event::e);
}

TEST_F(HsmLocalTransitionTest, f_sig)
{
    InSequence s;
    EXPECT_CALL(testHsmMock, dispatch(Event::f, _));
    EXPECT_CALL(testHsmMock, S11_exit());
    EXPECT_CALL(testHsmMock, S1_exit());
    EXPECT_CALL(testHsmMock, S1_f_sig());
    EXPECT_CALL(testHsmMock, S2_entry());
    EXPECT_CALL(testHsmMock, S21_entry());
    EXPECT_CALL(testHsmMock, S211_entry());
    EXPECT_CALL(testHsmMock, stateChange("S11", "S211"));
    exampleHsm.dispatch(Event::f);
}

TEST_F(HsmLocalTransitionTest, g_sig)
{
    gotoStateS211();
}

TEST_F(HsmLocalTransitionTest, h_sig)
{
    InSequence s;
    ASSERT_EQ(0, exampleHsm.foo());
    EXPECT_CALL(testHsmMock, dispatch(Event::h, _));
    exampleHsm.dispatch(Event::h);
    Mock::VerifyAndClearExpectations(&testHsmMock);

    exampleHsm.foo(1);
    EXPECT_CALL(testHsmMock, dispatch(Event::h, _));
    EXPECT_CALL(testHsmMock, S11_h_sig());
    exampleHsm.dispatch(Event::h);
    EXPECT_EQ(0, exampleHsm.foo());
}

TEST_F(HsmLocalTransitionTest, i_sig)
{
    gotoStateS3();
}

TEST_F(HsmLocalTransitionTest, S211_a_sig)
{
    gotoStateS211();
    InSequence s;
    EXPECT_CALL(testHsmMock, dispatch(Event::a, _));
    exampleHsm.dispatch(Event::a);
}

TEST_F(HsmLocalTransitionTest, S211_b_sig)
{
    gotoStateS211();
    InSequence s;
    EXPECT_CALL(testHsmMock, dispatch(Event::b, _));
    EXPECT_CALL(testHsmMock, S211_exit());
    EXPECT_CALL(testHsmMock, S21_b_sig());
    EXPECT_CALL(testHsmMock, S211_entry());
    EXPECT_CALL(testHsmMock, stateChange("S211", "S211"));
    exampleHsm.dispatch(Event::b);
}

TEST_F(HsmLocalTransitionTest, S211_c_sig)
{
    gotoStateS211();
    InSequence s;
    EXPECT_CALL(testHsmMock, dispatch(Event::c, _));
    EXPECT_CALL(testHsmMock, S211_exit());
    EXPECT_CALL(testHsmMock, S21_exit());
    EXPECT_CALL(testHsmMock, S2_exit());
    EXPECT_CALL(testHsmMock, S2_c_sig());
    EXPECT_CALL(testHsmMock, S1_entry());
    EXPECT_CALL(testHsmMock, S1_init());
    EXPECT_CALL(testHsmMock, S11_entry());
    EXPECT_CALL(testHsmMock, stateChange("S211", "S11"));
    exampleHsm.dispatch(Event::c);
}

TEST_F(HsmLocalTransitionTest, S211_d_sig)
{
    gotoStateS211();
    InSequence s;
    EXPECT_CALL(testHsmMock, dispatch(Event::d, _));
    EXPECT_CALL(testHsmMock, S211_exit());
    EXPECT_CALL(testHsmMock, S211_d_sig());
    EXPECT_CALL(testHsmMock, S21_init());
    EXPECT_CALL(testHsmMock, S211_entry());
    EXPECT_CALL(testHsmMock, stateChange("S211", "S211"));
    exampleHsm.dispatch(Event::d);
}

TEST_F(HsmLocalTransitionTest, S211_e_sig)
{
    gotoStateS211();
    InSequence s;
    EXPECT_CALL(testHsmMock, dispatch(Event::e, _));
    EXPECT_CALL(testHsmMock, S211_exit());
    EXPECT_CALL(testHsmMock, S21_exit());
    EXPECT_CALL(testHsmMock, S2_exit());
    EXPECT_CALL(testHsmMock, S0_e_sig());
    EXPECT_CALL(testHsmMock, S2_entry());
    EXPECT_CALL(testHsmMock, S21_entry());
    EXPECT_CALL(testHsmMock, S211_entry());
    EXPECT_CALL(testHsmMock, stateChange("S211", "S211"));
    exampleHsm.dispatch(Event::e);
}

TEST_F(HsmLocalTransitionTest, S211_f_sig)
{
    gotoStateS211();
    InSequence s;
    EXPECT_CALL(testHsmMock, dispatch(Event::f, _));
    EXPECT_CALL(testHsmMock, S211_exit());
    EXPECT_CALL(testHsmMock, S21_exit());
    EXPECT_CALL(testHsmMock, S2_exit());
    EXPECT_CALL(testHsmMock, S2_f_sig());
    EXPECT_CALL(testHsmMock, S1_entry());
    EXPECT_CALL(testHsmMock, S11_entry());
    EXPECT_CALL(testHsmMock, stateChange("S211", "S11"));
    exampleHsm.dispatch(Event::f);
}

TEST_F(HsmLocalTransitionTest, S211_g_sig)
{
    gotoStateS211();
    InSequence s;
    EXPECT_CALL(testHsmMock, dispatch(Event::g, _));
    EXPECT_CALL(testHsmMock, S211_exit());
    EXPECT_CALL(testHsmMock, S21_exit());
    EXPECT_CALL(testHsmMock, S2_exit());
    EXPECT_CALL(testHsmMock, S211_g_sig());
    EXPECT_CALL(testHsmMock, S0_init());
    EXPECT_CALL(testHsmMock, S1_entry());
    EXPECT_CALL(testHsmMock, S1_init());
    EXPECT_CALL(testHsmMock, S11_entry());
    EXPECT_CALL(testHsmMock, stateChange("S211", "S11"));
    EXPECT_EQ("S211", exampleHsm.currentStateName());
    exampleHsm.dispatch(Event::g);
    EXPECT_EQ("S11", exampleHsm.currentStateName());
}

TEST_F(HsmLocalTransitionTest, S211_h_sig)
{
    gotoStateS211();
    InSequence s;
    ASSERT_EQ(0, exampleHsm.foo());
    EXPECT_CALL(testHsmMock, dispatch(Event::h, _));
    EXPECT_CALL(testHsmMock, S211_exit());
    EXPECT_CALL(testHsmMock, S21_h_sig());
    EXPECT_CALL(testHsmMock, S21_init());
    EXPECT_CALL(testHsmMock, S211_entry());
    EXPECT_CALL(testHsmMock, stateChange("S211", "S211"));
    exampleHsm.dispatch(Event::h);
    Mock::VerifyAndClearExpectations(&testHsmMock);

    ASSERT_EQ(1, exampleHsm.foo());
    EXPECT_CALL(testHsmMock, dispatch(Event::h, _));
    exampleHsm.dispatch(Event::h);
}

TEST_F(HsmLocalTransitionTest, S3_a_sig)
{
    gotoStateS3();
    InSequence s;
    EXPECT_CALL(testHsmMock, dispatch(Event::a, _));
    EXPECT_CALL(testHsmMock, S3_exit());
    EXPECT_CALL(testHsmMock, S3_a_sig());
    EXPECT_CALL(testHsmMock, S4_entry());
    EXPECT_CALL(testHsmMock, stateChange("S3", "S4"));
    exampleHsm.dispatch(Event::a);
}

TEST_F(HsmLocalTransitionTest, S3_b_sig)
{
    gotoStateS3();
    InSequence s;
    EXPECT_CALL(testHsmMock, dispatch(Event::b, _));
    EXPECT_CALL(testHsmMock, S3_b_sig());
    exampleHsm.dispatch(Event::b);
}

} // unnamed namespace
