#include "agp/android_input.hpp"
#if defined(__ANDROID__)
namespace agp {
namespace {
void emit(InputEvent* out,std::size_t& count,std::size_t cap,InputType type,
          std::int64_t time,std::int32_t device,std::int32_t pointer,
          std::int32_t code,float x=0.0F,float y=0.0F,float value=0.0F) noexcept {
  if(count<cap) out[count++]=InputEvent{type,time,device,pointer,code,x,y,value};
}
}
std::size_t translate_android_input(const AInputEvent* input,InputEvent* out,std::size_t cap) noexcept {
  if(!input||!out||cap==0)return 0;
  std::size_t count=0;
  const auto device=AInputEvent_getDeviceId(input);
  if(AInputEvent_getType(input)==AINPUT_EVENT_TYPE_KEY){
    const auto action=AKeyEvent_getAction(input);
    const auto source=static_cast<std::uint32_t>(AInputEvent_getSource(input));
    const bool pad=(source & static_cast<std::uint32_t>(AINPUT_SOURCE_GAMEPAD))==static_cast<std::uint32_t>(AINPUT_SOURCE_GAMEPAD) ||
                   (source & static_cast<std::uint32_t>(AINPUT_SOURCE_JOYSTICK))==static_cast<std::uint32_t>(AINPUT_SOURCE_JOYSTICK);
    if(action==AKEY_EVENT_ACTION_DOWN||action==AKEY_EVENT_ACTION_UP)
      emit(out,count,cap,pad?InputType::GamepadButton:(action==AKEY_EVENT_ACTION_DOWN?InputType::KeyDown:InputType::KeyUp),
        AKeyEvent_getEventTime(input),device,0,AKeyEvent_getKeyCode(input),0,0,
        action==AKEY_EVENT_ACTION_DOWN?1.0F:0.0F);
    return count;
  }
  if(AInputEvent_getType(input)!=AINPUT_EVENT_TYPE_MOTION)return 0;
  const auto source=static_cast<std::uint32_t>(AInputEvent_getSource(input));
  const auto action=AMotionEvent_getAction(input);
  const auto masked=action & AMOTION_EVENT_ACTION_MASK;
  const auto time=AMotionEvent_getEventTime(input);
  if((source & static_cast<std::uint32_t>(AINPUT_SOURCE_JOYSTICK))==static_cast<std::uint32_t>(AINPUT_SOURCE_JOYSTICK)){
    constexpr int axes[]={AMOTION_EVENT_AXIS_X,AMOTION_EVENT_AXIS_Y,AMOTION_EVENT_AXIS_Z,
      AMOTION_EVENT_AXIS_RZ,AMOTION_EVENT_AXIS_HAT_X,AMOTION_EVENT_AXIS_HAT_Y,
      AMOTION_EVENT_AXIS_LTRIGGER,AMOTION_EVENT_AXIS_RTRIGGER};
    for(const int axis:axes)emit(out,count,cap,InputType::GamepadAxis,time,device,0,axis,0,0,
      AMotionEvent_getAxisValue(input,axis,0));
    return count;
  }
  const bool mouse=(source & static_cast<std::uint32_t>(AINPUT_SOURCE_MOUSE))==static_cast<std::uint32_t>(AINPUT_SOURCE_MOUSE);
  const auto n=AMotionEvent_getPointerCount(input);
  const auto index=static_cast<std::size_t>((action & AMOTION_EVENT_ACTION_POINTER_INDEX_MASK)>>AMOTION_EVENT_ACTION_POINTER_INDEX_SHIFT);
#if __ANDROID_API__ >= 33
  if(masked==AMOTION_EVENT_ACTION_BUTTON_PRESS||masked==AMOTION_EVENT_ACTION_BUTTON_RELEASE){
    emit(out,count,cap,masked==AMOTION_EVENT_ACTION_BUTTON_PRESS?InputType::MouseButtonDown:InputType::MouseButtonUp,
      time,device,0,static_cast<std::int32_t>(AMotionEvent_getActionButton(input)));
    return count;
  }
#endif
  if(masked==AMOTION_EVENT_ACTION_CANCEL){
    for(std::size_t i=0;i<n&&count<cap;++i)
      emit(out,count,cap,InputType::TouchCancel,time,device,AMotionEvent_getPointerId(input,i),0,
        AMotionEvent_getX(input,i),AMotionEvent_getY(input,i));
    return count;
  }
  if(mouse&&masked==AMOTION_EVENT_ACTION_SCROLL){
    emit(out,count,cap,InputType::MouseScroll,time,device,0,0,
      AMotionEvent_getAxisValue(input,AMOTION_EVENT_AXIS_HSCROLL,0),
      AMotionEvent_getAxisValue(input,AMOTION_EVENT_AXIS_VSCROLL,0));
    return count;
  }
  if(masked==AMOTION_EVENT_ACTION_DOWN||masked==AMOTION_EVENT_ACTION_POINTER_DOWN||
     masked==AMOTION_EVENT_ACTION_UP||masked==AMOTION_EVENT_ACTION_POINTER_UP){
    if(index>=n)return 0;
    const bool down=masked==AMOTION_EVENT_ACTION_DOWN||masked==AMOTION_EVENT_ACTION_POINTER_DOWN;
    if(mouse){
      // Legacy mouse click actions are reported as DOWN/UP on some Android devices.
      emit(out,count,cap,down?InputType::MouseButtonDown:InputType::MouseButtonUp,
        time,device,0,AMOTION_EVENT_BUTTON_PRIMARY,
        AMotionEvent_getX(input,index),AMotionEvent_getY(input,index));
    }else{
      emit(out,count,cap,down?InputType::TouchDown:InputType::TouchUp,time,device,
        AMotionEvent_getPointerId(input,index),0,AMotionEvent_getX(input,index),AMotionEvent_getY(input,index));
    }
    return count;
  }
  if(masked==AMOTION_EVENT_ACTION_MOVE||masked==AMOTION_EVENT_ACTION_HOVER_MOVE)
    for(std::size_t i=0;i<n&&count<cap;++i)
      emit(out,count,cap,mouse?InputType::MouseMove:InputType::TouchMove,time,device,
        AMotionEvent_getPointerId(input,i),0,AMotionEvent_getX(input,i),AMotionEvent_getY(input,i));
  return count;
}
}
#endif
