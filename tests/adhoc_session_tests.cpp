#include "mj360/adhoc_session.h"

#include <iostream>

int main() {
    using mj360::AdhocSession;
    using mj360::AdhocState;

    int checks = 0;
    int failures = 0;
    const auto check = [&](bool condition, const char *name) {
        ++checks;
        if (!condition) {
            ++failures;
            std::cerr << "FAIL: " << name << '\n';
        }
    };

    AdhocSession session;
    check(session.state() == AdhocState::Idle, "new session starts idle");
    check(session.begin(), "idle session can begin");
    check(session.state() == AdhocState::Connecting, "begin enters connecting");
    check(!session.begin(), "cannot begin twice");
    check(session.markConnected(), "connecting session can connect");
    check(session.state() == AdhocState::Connected, "connected state is recorded");
    check(!session.markConnected(), "cannot connect twice");
    check(!session.markFailed(), "connected session cannot fail as a connect attempt");
    check(!session.reset(), "connected session cannot reset as failed");
    check(session.close(), "connected session can close");
    check(session.state() == AdhocState::Idle, "close returns to idle");
    check(!session.close(), "idle session cannot close again");
    check(!session.markFailed(), "idle session cannot fail");
    check(session.begin(), "session can begin again");
    check(session.markFailed(), "connecting session can fail");
    check(session.state() == AdhocState::Failed, "failed state is recorded");
    check(!session.markConnected(), "failed session cannot connect");
    check(!session.close(), "failed session cannot close as connected");
    check(session.reset(), "failed session can reset");
    check(session.state() == AdhocState::Idle, "reset returns to idle");
    check(!session.reset(), "idle session cannot reset twice");

    std::cout << (failures == 0 ? "PASS" : "FAIL") << ": " << checks
              << " session-state checks, " << failures << " failures\n";
    return failures == 0 ? 0 : 1;
}
