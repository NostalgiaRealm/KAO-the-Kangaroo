//0044aad0: the film tail is checked before the ordinary logical dispatch.
//00429e40 counts eight8ms ticks between camera keys;45d190 selects the last shot.
export function nativeFilmTransition(tick, {frameCount,index,count,active=true,cameraEnabled=true}={}) {
  const result={remaining:null,closeMask:null,nextScene:false};
  if((tick&3)!==0||!active)return result;
  result.remaining=cameraEnabled?(((frameCount*8-8)>>>0)-(tick>>>0))|0:-1;
  if(result.remaining===0)result.nextScene=true;
  else if(result.remaining===124&&index===count-1)result.closeMask={duration:124,model:0};
  return result;
}

//State16 opens after the entire outro sequence loads. Later shots are swaps
//inside45c630; they do not repeat this state16 opening. Intro has no such call.
export function nativeFilmOpening(kind,index,{enabled=true}={}) {
  return enabled&&kind==='outro'&&index===0?{duration:125,model:0}:null;
}
