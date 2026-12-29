#include "agp/audio/oboe_output.hpp"
#if defined(AGP_HAS_OBOE)
namespace agp::audio {
OboeOutput::~OboeOutput(){close();}
bool OboeOutput::open(AudioRenderCallback cb,void* user,std::int32_t rate,std::int32_t channels) noexcept {
 close(); last_error_.store(0,std::memory_order_release); if(rate<=0||(channels!=1&&channels!=2)||cb==nullptr)return false; callback_=cb;user_=user;channels_=channels;
 oboe::AudioStreamBuilder b; b.setDirection(oboe::Direction::Output)->setFormat(oboe::AudioFormat::Float)->setChannelCount(channels)->setSampleRate(rate)->setPerformanceMode(oboe::PerformanceMode::LowLatency)->setSharingMode(oboe::SharingMode::Exclusive)->setUsage(oboe::Usage::Game)->setDataCallback(this)->setErrorCallback(this);
 auto r=b.openStream(stream_);if(r!=oboe::Result::OK||!stream_){if(stream_){(void)stream_->close();stream_.reset();}b.setSharingMode(oboe::SharingMode::Shared);r=b.openStream(stream_);if(r!=oboe::Result::OK||!stream_){callback_=nullptr;user_=nullptr;return false;}}
 if(stream_->requestStart()!=oboe::Result::OK){close();return false;}return true;
}
void OboeOutput::close() noexcept {if(stream_){(void)stream_->requestStop();(void)stream_->close();stream_.reset();}callback_=nullptr;user_=nullptr;}
bool OboeOutput::is_open() const noexcept{return stream_&&stream_->getState()==oboe::StreamState::Started;}
oboe::DataCallbackResult OboeOutput::onAudioReady(oboe::AudioStream*,void* data,std::int32_t frames){if(!callback_||!data||frames<=0)return oboe::DataCallbackResult::Stop;callback_(static_cast<float*>(data),frames,channels_,user_);return oboe::DataCallbackResult::Continue;}
void OboeOutput::onErrorAfterClose(oboe::AudioStream*,oboe::Result error){last_error_.store(static_cast<std::int32_t>(error),std::memory_order_release);}
}
#endif
