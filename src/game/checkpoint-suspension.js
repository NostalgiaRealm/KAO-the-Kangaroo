/**004485b0: elapsed is signed32 subtraction after the archive restores the
 * original game tick. This pauses selected world systems, never the hero. */
export function nativeCheckpointSuspended(tick,lastLoadTick=-125000,{releaseVersion=1,movieActive=false,menuEnabled=false}={}){
 const elapsed=(tick-lastLoadTick)|0;
 return !!releaseVersion&&!movieActive&&!menuEnabled&&elapsed>=4&&elapsed<=186;
}
/**Only actual native LoadState paths call loaded(). Fresh scene creation and
 * a death retry without a saved checkpoint do not begin the grace period. */
export class NativeCheckpointSuspension {
 constructor({releaseVersion=1,menuEnabled=false}={}){this.releaseVersion=releaseVersion;this.menuEnabled=menuEnabled;this.lastLoadTick=-125000;}
 loaded(tick){this.lastLoadTick=tick|0;}
 clear(){this.lastLoadTick=-125000;}
 active(tick,options={}){return nativeCheckpointSuspended(tick,this.lastLoadTick,{releaseVersion:this.releaseVersion,menuEnabled:this.menuEnabled,...options});}
 capture(){return {lastLoadTick:this.lastLoadTick};}
 restore(snapshot){this.lastLoadTick=snapshot?.lastLoadTick??-125000;}
}
