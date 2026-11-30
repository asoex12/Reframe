#include "mj360/adhoc_session.h"

namespace mj360 {

bool AdhocSession::begin() noexcept {
    if (state_ != AdhocState::Idle)
        return false;
    state_ = AdhocState::Connecting;
    return true;
}

bool AdhocSession::markConnected() noexcept {
    if (state_ != AdhocState::Connecting)
        return false;
    state_ = AdhocState::Connected;
    return true;
}

bool AdhocSession::markFailed() noexcept {
    if (state_ != AdhocState::Connecting)
        return false;
    state_ = AdhocState::Failed;
    return true;
}

bool AdhocSession::reset() noexcept {
    if (state_ != AdhocState::Failed)
        return false;
    state_ = AdhocState::Idle;
    return true;
}

bool AdhocSession::close() noexcept {
    if (state_ != AdhocState::Connected && state_ != AdhocState::Connecting)
        return false;
    state_ = AdhocState::Idle;
    return true;
}

}  // namespace mj360
