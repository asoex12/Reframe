#ifndef MJ360_ADHOC_SESSION_H
#define MJ360_ADHOC_SESSION_H

namespace mj360 {

enum class AdhocState {
    Idle,
    Connecting,
    Connected,
    Failed,
};

// Transport-independent state model. The PPSSPP sceNetAdhoc/aemu_postoffice
// implementation will be connected behind this boundary during core integration.
class AdhocSession final {
public:
    AdhocState state() const noexcept { return state_; }

    bool begin() noexcept;
    bool markConnected() noexcept;
    bool markFailed() noexcept;
    bool reset() noexcept;
    bool close() noexcept;

private:
    AdhocState state_{AdhocState::Idle};
};

}  // namespace mj360

#endif
