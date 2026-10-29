/** World-map key sequences: loader 004b0500/parser 004b0e70 (text/cheatspc.def)
 * and matcher 004b1580, called first by the map input 004aea00 while no menu
 * is open (557d40). Tokens index the 14-entry action table at 4df95c; the
 * same index is the logical action tested by 004a5600, so sequences follow
 * the player's current bindings. */
export const NATIVE_CHEAT_TOKENS=['FORW','BACK','TRNL','TRNR','TRNH','DROP','LOOK','FIRE1','FIRE2','FIRE3','STRL','STRR','JUMP','HOME'];
const ACTIONS=['forward','backward','turnLeft','turnRight','turnAround','checkpoint','look','punch','tail','glove','strafeLeft','strafeRight','jump','cameraHome'];
/** Pointer table 4dfec0 order; the matched index selects jump table 4b1800. */
export const NATIVE_CHEAT_SEQUENCES=['NextLevel','AllLevels','ExtraChkPnt','ExtraGlove','ExtraLife','UnlimitedChkPnts','UnlimitedGlove','UnlimitedLifes','UnlimitedEnergy'];
const MAX_KEYS=10;

const token=name=>{const i=NATIVE_CHEAT_TOKENS.indexOf(String(name).trim().toUpperCase());return i<0?0:i;}; //"bad key description" -> FORW
export function parseNativeCheats(text){
  const values=new Map();
  for(const line of String(text).split(/\r?\n/)){const equals=line.indexOf('=');if(equals>=0)values.set(line.slice(0,equals).trim().toLowerCase(),line.slice(equals+1).trim());}
  const start=token(values.get('keycheatstart')??'JUMP');
  const sequences=NATIVE_CHEAT_SEQUENCES.map(name=>{
    const list=(values.get(`seq${name}`.toLowerCase())??'').split(',').map(s=>s.trim()).filter(Boolean);
    if(list.length>=MAX_KEYS)throw new Error(`cheatspc.def Seq${name}: sequence too long (max ${MAX_KEYS-1} keys)`);
    return list.map(token);
  });
  return {start,sequences};
}

export class NativeCheatMatcher {
  constructor({start,sequences}){this.start=start;this.sequences=sequences;this.reset();}
  reset(){this.active=false;this.count=0;this.last=-1;this.buffer=[];}
  /** Returns null while the start action is released. Otherwise the map
   * input is consumed: {id} names a completed sequence, or id is null. One new
   * key is taken per frame, lowest index first; a repeated key needs a release. */
  update(held){
    const has=i=>held.has(ACTIONS[i]);
    if(!has(this.start)){this.reset();return null;}
    if(!this.active){this.count=0;this.last=-1;}
    this.active=true;
    let i=0;
    for(;i<NATIVE_CHEAT_TOKENS.length;i++){
      if(i===this.last||i===this.start||!has(i))continue;
      this.buffer[this.count++]=i;this.last=i;break;
    }
    if(i===NATIVE_CHEAT_TOKENS.length&&this.last>=0&&!has(this.last))this.last=-1;
    const id=this.sequences.findIndex(s=>s.length===this.count&&s.every((t,k)=>t===this.buffer[k]));
    //4b17da-4b17f1: a match, or a tenth unmatched key, fully resets.
    if(id>=0){this.reset();return {id};}
    if(this.count>=MAX_KEYS)this.reset();
    return {id:null};
  }
}
