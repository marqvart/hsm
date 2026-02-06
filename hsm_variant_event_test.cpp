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
#include "boost_event_visitor.h"
#include "composite_state.h"
#include "direct_event_dispatcher.h"
#include "initial_transition.h"
#include "leaf_state.h"
#include "silent_state_reporter.h"
#include "top_state.h"
#include <boost/variant.hpp>
#include <gmock/gmock.h>

using namespace hsm;
using namespace std;

namespace {

struct TestCounters {
    unsigned copyConstruction = 0;
    unsigned moveConstruction = 0;
};

class TestEventBase {
public:
    TestEventBase(TestCounters& testCounters)
        : testCounters_(testCounters)
    {
    }

    TestEventBase(const TestEventBase& other)
        : testCounters_(other.testCounters_)
    {
        ++testCounters_.copyConstruction;
    }

    TestEventBase(TestEventBase&& other)
        : testCounters_(other.testCounters_)
    {
        ++testCounters_.moveConstruction;
    }

private:
    TestCounters& testCounters_;
};

struct A : TestEventBase {
    using TestEventBase::TestEventBase;
};

struct B : TestEventBase {
    using TestEventBase::TestEventBase;
};

struct C : TestEventBase {
    using TestEventBase::TestEventBase;
};

struct D : TestEventBase {
    using TestEventBase::TestEventBase;
};

struct E : TestEventBase {
    using TestEventBase::TestEventBase;
};

struct F : TestEventBase {
    using TestEventBase::TestEventBase;
};

struct G : TestEventBase {
    using TestEventBase::TestEventBase;
};

struct H : TestEventBase {
    using TestEventBase::TestEventBase;
};

using Event = boost::variant<A, B, C, D, E, F, G, H>;

class TestHsmMock {
public:
    TestHsmMock();
    MOCK_METHOD0(S0_init, void());
    MOCK_METHOD0(S0_entry, void());
    MOCK_METHOD0(S0_exit, void());
    MOCK_METHOD0(S0_e_sig, void());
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
};

class Top;

class ExampleVariantEventHsm : public HSM<ExampleVariantEventHsm, Top, Event> {
public:
    ExampleVariantEventHsm(TestHsmMock& testHsmMock);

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

class Top : public TopState<ExampleVariantEventHsm, Event> {
public:
    static void Initial(ExampleVariantEventHsm& stateMachine);
};

class S0 : public CompositeState<Top, S0> {
public:
    static void Initial(ExampleVariantEventHsm& stateMachine);
    static void Entry(ExampleVariantEventHsm& stateMachine);
    static void Exit(ExampleVariantEventHsm& stateMachine);
    template <typename CurrentState>
    void handle(StateMachineType& stateMachine, const CurrentState& currentState, StateMachineType::EventType&& event)
            const;
};

class S1 : public CompositeState<S0, S1> {
public:
    static void Initial(ExampleVariantEventHsm& stateMachine);
    static void Entry(ExampleVariantEventHsm& stateMachine);
    static void Exit(ExampleVariantEventHsm& stateMachine);
    template <typename CurrentState>
    void handle(StateMachineType& stateMachine, const CurrentState& currentState, StateMachineType::EventType&& event)
            const;
};

class S11 : public LeafState<S1, S11> {
public:
    static void Entry(ExampleVariantEventHsm& stateMachine);
    static void Exit(ExampleVariantEventHsm& stateMachine);
    static const string& StateName();
    template <typename CurrentState>
    void handle(StateMachineType& stateMachine, const CurrentState& currentState, StateMachineType::EventType&& event)
            const;
};

class S2 : public CompositeState<S0, S2> {
public:
    static void Initial(ExampleVariantEventHsm& stateMachine);
    static void Entry(ExampleVariantEventHsm& stateMachine);
    static void Exit(ExampleVariantEventHsm& stateMachine);
    template <typename CurrentState>
    void handle(StateMachineType& stateMachine, const CurrentState& currentState, StateMachineType::EventType&& event)
            const;
};

class S21 : public CompositeState<S2, S21> {
public:
    static void Initial(ExampleVariantEventHsm& stateMachine);
    static void Entry(ExampleVariantEventHsm& stateMachine);
    static void Exit(ExampleVariantEventHsm& stateMachine);
    template <typename CurrentState>
    void handle(StateMachineType& stateMachine, const CurrentState& currentState, StateMachineType::EventType&& event)
            const;
};

class S211 : public LeafState<S21, S211> {
public:
    static void Entry(ExampleVariantEventHsm& stateMachine);
    static void Exit(ExampleVariantEventHsm& stateMachine);
    static const string& StateName();
    template <typename CurrentState>
    void handle(StateMachineType& stateMachine, const CurrentState& currentState, StateMachineType::EventType&& event)
            const;
};

// State Top
void Top::Initial(ExampleVariantEventHsm& stateMachine)
{
    InitialTransition<S0> i(stateMachine);
}

// State S0
void S0::Initial(ExampleVariantEventHsm& stateMachine)
{
    InitialTransition<S1> i(stateMachine);
    stateMachine.testHsmMock().S0_init();
}

void S0::Entry(ExampleVariantEventHsm& stateMachine)
{
    stateMachine.testHsmMock().S0_entry();
}

template <typename CurrentState>
void S0::handle(StateMachineType& stateMachine, const CurrentState& currentState, StateMachineType::EventType&& event)
        const
{
    ApplyBoostEventVisitor(
            std::move(event),
            [&stateMachine](E&) {
                Transition<CurrentState, S211> t(stateMachine);
                stateMachine.testHsmMock().S0_e_sig();
            },
            [this, &stateMachine, &currentState](auto& e) {
                this->handleInSuperState(stateMachine, currentState, move(e));
            });
}

void S0::Exit(ExampleVariantEventHsm& stateMachine)
{
    stateMachine.testHsmMock().S0_exit();
}

// State S1
void S1::Initial(ExampleVariantEventHsm& stateMachine)
{
    InitialTransition<S11> i(stateMachine);
    stateMachine.testHsmMock().S1_init();
}

void S1::Entry(ExampleVariantEventHsm& stateMachine)
{
    stateMachine.testHsmMock().S1_entry();
}

template <typename CurrentState>
void S1::handle(StateMachineType& stateMachine, const CurrentState& currentState, StateMachineType::EventType&& event)
        const
{
    ApplyBoostEventVisitor(
            std::move(event),
            [&stateMachine](A&) {
                Transition<CurrentState, S1> t(stateMachine);
                stateMachine.testHsmMock().S1_a_sig();
            },
            [&stateMachine](B&) {
                Transition<CurrentState, S11> t(stateMachine);
                stateMachine.testHsmMock().S1_b_sig();
            },
            [&stateMachine](C&) {
                Transition<CurrentState, S2> t(stateMachine);
                stateMachine.testHsmMock().S1_c_sig();
            },
            [&stateMachine](D&) {
                Transition<CurrentState, S0> t(stateMachine);
                stateMachine.testHsmMock().S1_d_sig();
            },
            [&stateMachine](F&) {
                Transition<CurrentState, S211> t(stateMachine);
                stateMachine.testHsmMock().S1_f_sig();
            },
            [this, &stateMachine, &currentState](auto& e) {
                this->handleInSuperState(stateMachine, currentState, move(e));
            });
}

void S1::Exit(ExampleVariantEventHsm& stateMachine)
{
    stateMachine.testHsmMock().S1_exit();
}

// State S11
void S11::Entry(ExampleVariantEventHsm& stateMachine)
{
    stateMachine.testHsmMock().S11_entry();
}

template <typename CurrentState>
void S11::handle(StateMachineType& stateMachine, const CurrentState& currentState, StateMachineType::EventType&& event)
        const
{
    ApplyBoostEventVisitor(
            std::move(event),
            [&stateMachine](G&) {
                Transition<CurrentState, S211> t(stateMachine);
                stateMachine.testHsmMock().S11_g_sig();
            },
            [this, &stateMachine, &currentState](H& e) {
                if (stateMachine.foo()) {
                    stateMachine.testHsmMock().S11_h_sig();
                    stateMachine.foo(0);
                    return;
                }
                this->handleInSuperState(stateMachine, currentState, move(e));
            },
            [this, &stateMachine, &currentState](auto& e) {
                this->handleInSuperState(stateMachine, currentState, move(e));
            });
}

void S11::Exit(ExampleVariantEventHsm& stateMachine)
{
    stateMachine.testHsmMock().S11_exit();
}

const string& S11::StateName()
{
    static const string Name("S11");
    return Name;
}

// State S2
void S2::Initial(ExampleVariantEventHsm& stateMachine)
{
    InitialTransition<S21> i(stateMachine);
    stateMachine.testHsmMock().S2_init();
}

void S2::Entry(ExampleVariantEventHsm& stateMachine)
{
    stateMachine.testHsmMock().S2_entry();
}

template <typename CurrentState>
void S2::handle(StateMachineType& stateMachine, const CurrentState& currentState, StateMachineType::EventType&& event)
        const
{
    ApplyBoostEventVisitor(
            std::move(event),
            [&stateMachine](C&) {
                Transition<CurrentState, S1> t(stateMachine);
                stateMachine.testHsmMock().S2_c_sig();
            },
            [&stateMachine](F&) {
                Transition<CurrentState, S11> t(stateMachine);
                stateMachine.testHsmMock().S2_f_sig();
            },
            [this, &stateMachine, &currentState](auto& e) {
                this->handleInSuperState(stateMachine, currentState, move(e));
            });
}

void S2::Exit(ExampleVariantEventHsm& stateMachine)
{
    stateMachine.testHsmMock().S2_exit();
}

// State S21
void S21::Initial(ExampleVariantEventHsm& stateMachine)
{
    InitialTransition<S211> i(stateMachine);
    stateMachine.testHsmMock().S21_init();
}

void S21::Entry(ExampleVariantEventHsm& stateMachine)
{
    stateMachine.testHsmMock().S21_entry();
}

template <typename CurrentState>
void S21::handle(StateMachineType& stateMachine, const CurrentState& currentState, StateMachineType::EventType&& event)
        const
{
    ApplyBoostEventVisitor(
            std::move(event),
            [&stateMachine](B&) {
                Transition<CurrentState, S211> t(stateMachine);
                stateMachine.testHsmMock().S21_b_sig();
            },
            [this, &stateMachine, &currentState](H& e) {
                if (!stateMachine.foo()) {
                    Transition<CurrentState, S21> t(stateMachine);
                    stateMachine.testHsmMock().S21_h_sig();
                    stateMachine.foo(1);
                    return;
                }
                this->handleInSuperState(stateMachine, currentState, move(e));
            },
            [this, &stateMachine, &currentState](auto& e) {
                this->handleInSuperState(stateMachine, currentState, move(e));
            });
}

void S21::Exit(ExampleVariantEventHsm& stateMachine)
{
    stateMachine.testHsmMock().S21_exit();
}

// State S211
void S211::Entry(ExampleVariantEventHsm& stateMachine)
{
    stateMachine.testHsmMock().S211_entry();
}

template <typename CurrentState>
void S211::handle(StateMachineType& stateMachine, const CurrentState& currentState, StateMachineType::EventType&& event)
        const
{
    ApplyBoostEventVisitor(
            std::move(event),
            [&stateMachine](D&) {
                Transition<CurrentState, S21> t(stateMachine);
                stateMachine.testHsmMock().S211_d_sig();
            },
            [&stateMachine](G&) {
                Transition<CurrentState, S0> t(stateMachine);
                stateMachine.testHsmMock().S211_g_sig();
            },
            [this, &stateMachine, &currentState](auto& e) {
                this->handleInSuperState(stateMachine, currentState, move(e));
            });
}

void S211::Exit(ExampleVariantEventHsm& stateMachine)
{
    stateMachine.testHsmMock().S211_exit();
}

const string& S211::StateName()
{
    static const string Name("S211");
    return Name;
}

ExampleVariantEventHsm::ExampleVariantEventHsm(TestHsmMock& testHsmMock)
    : foo_(0)
    , testHsmMock_(testHsmMock)
{
    initial();
}

TestHsmMock::TestHsmMock()
{
    testing::InSequence s;
    EXPECT_CALL(*this, S0_entry());
    EXPECT_CALL(*this, S0_init());
    EXPECT_CALL(*this, S1_entry());
    EXPECT_CALL(*this, S1_init());
    EXPECT_CALL(*this, S11_entry());
}

class TestVariantEventHsm : public testing::Test {
public:
    TestVariantEventHsm();

    void gotoStateS211();

public:
    TestHsmMock testHsmMock;
    ExampleVariantEventHsm exampleHsm;
};

TestVariantEventHsm::TestVariantEventHsm()
    : exampleHsm(testHsmMock)
{
}

void TestVariantEventHsm::gotoStateS211()
{
    TestCounters testCounters;
    testing::InSequence s;
    EXPECT_CALL(testHsmMock, S11_exit());
    EXPECT_CALL(testHsmMock, S1_exit());
    EXPECT_CALL(testHsmMock, S11_g_sig());
    EXPECT_CALL(testHsmMock, S2_entry());
    EXPECT_CALL(testHsmMock, S21_entry());
    EXPECT_CALL(testHsmMock, S211_entry());
    exampleHsm.dispatch(G(testCounters));
    EXPECT_EQ(0u, testCounters.copyConstruction);
    EXPECT_EQ(1u, testCounters.moveConstruction);
    ASSERT_TRUE(exampleHsm.isCurrentState(S211::instance()));
}

TEST_F(TestVariantEventHsm, a_sig)
{
    TestCounters testCounters;
    testing::InSequence s;
    EXPECT_CALL(testHsmMock, S11_exit());
    EXPECT_CALL(testHsmMock, S1_exit());
    EXPECT_CALL(testHsmMock, S1_a_sig());
    EXPECT_CALL(testHsmMock, S1_entry());
    EXPECT_CALL(testHsmMock, S1_init());
    EXPECT_CALL(testHsmMock, S11_entry());
    exampleHsm.dispatch(A(testCounters));
    EXPECT_EQ(0u, testCounters.copyConstruction);
    EXPECT_EQ(2u, testCounters.moveConstruction);
}

TEST_F(TestVariantEventHsm, b_sig)
{
    TestCounters testCounters;
    testing::InSequence s;
    EXPECT_CALL(testHsmMock, S11_exit());
    EXPECT_CALL(testHsmMock, S1_exit());
    EXPECT_CALL(testHsmMock, S1_b_sig());
    EXPECT_CALL(testHsmMock, S1_entry());
    EXPECT_CALL(testHsmMock, S11_entry());
    exampleHsm.dispatch(B(testCounters));
    EXPECT_EQ(0u, testCounters.copyConstruction);
    EXPECT_EQ(2u, testCounters.moveConstruction);
}

TEST_F(TestVariantEventHsm, c_sig)
{
    TestCounters testCounters;
    testing::InSequence s;
    EXPECT_CALL(testHsmMock, S11_exit());
    EXPECT_CALL(testHsmMock, S1_exit());
    EXPECT_CALL(testHsmMock, S1_c_sig());
    EXPECT_CALL(testHsmMock, S2_entry());
    EXPECT_CALL(testHsmMock, S2_init());
    EXPECT_CALL(testHsmMock, S21_entry());
    EXPECT_CALL(testHsmMock, S21_init());
    EXPECT_CALL(testHsmMock, S211_entry());
    exampleHsm.dispatch(C(testCounters));
    EXPECT_EQ(0u, testCounters.copyConstruction);
    EXPECT_EQ(2u, testCounters.moveConstruction);
}

TEST_F(TestVariantEventHsm, d_sig)
{
    TestCounters testCounters;
    testing::InSequence s;
    EXPECT_CALL(testHsmMock, S11_exit());
    EXPECT_CALL(testHsmMock, S1_exit());
    EXPECT_CALL(testHsmMock, S0_exit());
    EXPECT_CALL(testHsmMock, S1_d_sig());
    EXPECT_CALL(testHsmMock, S0_entry());
    EXPECT_CALL(testHsmMock, S0_init());
    EXPECT_CALL(testHsmMock, S1_entry());
    EXPECT_CALL(testHsmMock, S1_init());
    EXPECT_CALL(testHsmMock, S11_entry());
    exampleHsm.dispatch(D(testCounters));
    EXPECT_EQ(0u, testCounters.copyConstruction);
    EXPECT_EQ(2u, testCounters.moveConstruction);
}

TEST_F(TestVariantEventHsm, e_sig)
{
    TestCounters testCounters;
    testing::InSequence s;
    EXPECT_CALL(testHsmMock, S11_exit());
    EXPECT_CALL(testHsmMock, S1_exit());
    EXPECT_CALL(testHsmMock, S0_exit());
    EXPECT_CALL(testHsmMock, S0_e_sig());
    EXPECT_CALL(testHsmMock, S0_entry());
    EXPECT_CALL(testHsmMock, S2_entry());
    EXPECT_CALL(testHsmMock, S21_entry());
    EXPECT_CALL(testHsmMock, S211_entry());
    exampleHsm.dispatch(E(testCounters));
    EXPECT_EQ(0u, testCounters.copyConstruction);
    EXPECT_EQ(3u, testCounters.moveConstruction);
}

TEST_F(TestVariantEventHsm, f_sig)
{
    TestCounters testCounters;
    testing::InSequence s;
    EXPECT_CALL(testHsmMock, S11_exit());
    EXPECT_CALL(testHsmMock, S1_exit());
    EXPECT_CALL(testHsmMock, S1_f_sig());
    EXPECT_CALL(testHsmMock, S2_entry());
    EXPECT_CALL(testHsmMock, S21_entry());
    EXPECT_CALL(testHsmMock, S211_entry());
    exampleHsm.dispatch(F(testCounters));
    EXPECT_EQ(0u, testCounters.copyConstruction);
    EXPECT_EQ(2u, testCounters.moveConstruction);
}

TEST_F(TestVariantEventHsm, g_sig)
{
    gotoStateS211();
}

TEST_F(TestVariantEventHsm, h_sig)
{
    TestCounters testCounters;
    testing::InSequence s;
    ASSERT_EQ(0, exampleHsm.foo());
    exampleHsm.dispatch(H(testCounters));
    EXPECT_EQ(0u, testCounters.copyConstruction);
    EXPECT_EQ(4u, testCounters.moveConstruction);
    testing::Mock::VerifyAndClearExpectations(&testHsmMock);
    testCounters.moveConstruction = 0;

    exampleHsm.foo(1);
    EXPECT_CALL(testHsmMock, S11_h_sig());
    exampleHsm.dispatch(H(testCounters));
    EXPECT_EQ(0u, testCounters.copyConstruction);
    EXPECT_EQ(1u, testCounters.moveConstruction);
    EXPECT_EQ(0, exampleHsm.foo());
}

TEST_F(TestVariantEventHsm, S211_a_sig)
{
    TestCounters testCounters;
    gotoStateS211();
    testing::InSequence s;
    exampleHsm.dispatch(A(testCounters));
    EXPECT_EQ(0u, testCounters.copyConstruction);
    EXPECT_EQ(5u, testCounters.moveConstruction);
}

TEST_F(TestVariantEventHsm, S211_b_sig)
{
    TestCounters testCounters;
    gotoStateS211();
    testing::InSequence s;
    EXPECT_CALL(testHsmMock, S211_exit());
    EXPECT_CALL(testHsmMock, S21_exit());
    EXPECT_CALL(testHsmMock, S21_b_sig());
    EXPECT_CALL(testHsmMock, S21_entry());
    EXPECT_CALL(testHsmMock, S211_entry());
    exampleHsm.dispatch(B(testCounters));
    EXPECT_EQ(0u, testCounters.copyConstruction);
    EXPECT_EQ(2u, testCounters.moveConstruction);
}

TEST_F(TestVariantEventHsm, S211_c_sig)
{
    TestCounters testCounters;
    gotoStateS211();
    testing::InSequence s;
    EXPECT_CALL(testHsmMock, S211_exit());
    EXPECT_CALL(testHsmMock, S21_exit());
    EXPECT_CALL(testHsmMock, S2_exit());
    EXPECT_CALL(testHsmMock, S2_c_sig());
    EXPECT_CALL(testHsmMock, S1_entry());
    EXPECT_CALL(testHsmMock, S1_init());
    EXPECT_CALL(testHsmMock, S11_entry());
    exampleHsm.dispatch(C(testCounters));
    EXPECT_EQ(0u, testCounters.copyConstruction);
    EXPECT_EQ(3u, testCounters.moveConstruction);
}

TEST_F(TestVariantEventHsm, S211_d_sig)
{
    TestCounters testCounters;
    gotoStateS211();
    testing::InSequence s;
    EXPECT_CALL(testHsmMock, S211_exit());
    EXPECT_CALL(testHsmMock, S21_exit());
    EXPECT_CALL(testHsmMock, S211_d_sig());
    EXPECT_CALL(testHsmMock, S21_entry());
    EXPECT_CALL(testHsmMock, S21_init());
    EXPECT_CALL(testHsmMock, S211_entry());
    exampleHsm.dispatch(D(testCounters));
    EXPECT_EQ(0u, testCounters.copyConstruction);
    EXPECT_EQ(1u, testCounters.moveConstruction);
}

TEST_F(TestVariantEventHsm, S211_e_sig)
{
    TestCounters testCounters;
    gotoStateS211();
    testing::InSequence s;
    EXPECT_CALL(testHsmMock, S211_exit());
    EXPECT_CALL(testHsmMock, S21_exit());
    EXPECT_CALL(testHsmMock, S2_exit());
    EXPECT_CALL(testHsmMock, S0_exit());
    EXPECT_CALL(testHsmMock, S0_e_sig());
    EXPECT_CALL(testHsmMock, S0_entry());
    EXPECT_CALL(testHsmMock, S2_entry());
    EXPECT_CALL(testHsmMock, S21_entry());
    EXPECT_CALL(testHsmMock, S211_entry());
    exampleHsm.dispatch(E(testCounters));
    EXPECT_EQ(0u, testCounters.copyConstruction);
    EXPECT_EQ(4u, testCounters.moveConstruction);
}

TEST_F(TestVariantEventHsm, S211_f_sig)
{
    TestCounters testCounters;
    gotoStateS211();
    testing::InSequence s;
    EXPECT_CALL(testHsmMock, S211_exit());
    EXPECT_CALL(testHsmMock, S21_exit());
    EXPECT_CALL(testHsmMock, S2_exit());
    EXPECT_CALL(testHsmMock, S2_f_sig());
    EXPECT_CALL(testHsmMock, S1_entry());
    EXPECT_CALL(testHsmMock, S11_entry());
    exampleHsm.dispatch(F(testCounters));
    EXPECT_EQ(0u, testCounters.copyConstruction);
    EXPECT_EQ(3u, testCounters.moveConstruction);
}

TEST_F(TestVariantEventHsm, S211_g_sig)
{
    TestCounters testCounters;
    gotoStateS211();
    testing::InSequence s;
    EXPECT_CALL(testHsmMock, S211_exit());
    EXPECT_CALL(testHsmMock, S21_exit());
    EXPECT_CALL(testHsmMock, S2_exit());
    EXPECT_CALL(testHsmMock, S0_exit());
    EXPECT_CALL(testHsmMock, S211_g_sig());
    EXPECT_CALL(testHsmMock, S0_entry());
    EXPECT_CALL(testHsmMock, S0_init());
    EXPECT_CALL(testHsmMock, S1_entry());
    EXPECT_CALL(testHsmMock, S1_init());
    EXPECT_CALL(testHsmMock, S11_entry());
    exampleHsm.dispatch(G(testCounters));
    EXPECT_EQ(0u, testCounters.copyConstruction);
    EXPECT_EQ(1u, testCounters.moveConstruction);
}

TEST_F(TestVariantEventHsm, S211_h_sig)
{
    TestCounters testCounters;
    gotoStateS211();
    testing::InSequence s;
    ASSERT_EQ(0, exampleHsm.foo());
    EXPECT_CALL(testHsmMock, S211_exit());
    EXPECT_CALL(testHsmMock, S21_exit());
    EXPECT_CALL(testHsmMock, S21_h_sig());
    EXPECT_CALL(testHsmMock, S21_entry());
    EXPECT_CALL(testHsmMock, S21_init());
    EXPECT_CALL(testHsmMock, S211_entry());
    exampleHsm.dispatch(H(testCounters));
    EXPECT_EQ(0u, testCounters.copyConstruction);
    EXPECT_EQ(2u, testCounters.moveConstruction);
    testing::Mock::VerifyAndClearExpectations(&testHsmMock);
    testCounters.moveConstruction = 0;

    ASSERT_EQ(1, exampleHsm.foo());
    exampleHsm.dispatch(H(testCounters));
    EXPECT_EQ(0u, testCounters.copyConstruction);
    EXPECT_EQ(5u, testCounters.moveConstruction);
}

TEST(TestCopyMoveTestCode, copyMoveCounted)
{
    TestCounters testCounters;

    A a(testCounters);
    ASSERT_EQ(0u, testCounters.copyConstruction);
    ASSERT_EQ(0u, testCounters.moveConstruction);

    A a2(a);
    EXPECT_EQ(1u, testCounters.copyConstruction);
    EXPECT_EQ(0u, testCounters.moveConstruction);

    A a3(move(a));
    EXPECT_EQ(1u, testCounters.copyConstruction);
    EXPECT_EQ(1u, testCounters.moveConstruction);
}

} // unnamed namespace
