#pragma once
#if defined(AGP_HAS_OBOE)
#include <oboe/Oboe.h>
#include <cstdint>
#include <atomic>
#include <memory>
namespace agp::audio {
using AudioRenderCallback=void(*)(float*,std::int32_t,std::int32_t,void*);
class OboeOutput final:public oboe::AudioStreamDataCallback,public oboe::AudioStreamErrorCallback {
public:
 OboeOutput()=default; OboeOutput(const OboeOutput&)=delete; OboeOutput& operator=(const OboeOutput&)=delete; ~OboeOutput() override;
 bool open(AudioRenderCallback,void*,std::int32_t sample_rate=48000,std::int32_t channels=2) noexcept;
 void close() noexcept; [[nodiscard]] bool is_open() const noexcept;
 [[nodiscard]] std::int32_t last_error() const noexcept { return last_error_.load(std::memory_order_acquire); }
 oboe::DataCallbackResult onAudioReady(oboe::AudioStream*,void*,std::int32_t) override;
 void onErrorAfterClose(oboe::AudioStream*,oboe::Result) override;
private: std::shared_ptr<oboe::AudioStream> stream_; AudioRenderCallback callback_{nullptr}; void* user_{nullptr}; std::int32_t channels_{2}; std::atomic<std::int32_t> last_error_{0};
};
}
#endif
