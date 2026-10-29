// 494c00 advances this session clock before the particle dispatcher. Resource
// init/cleanup (493ef0/493f10) clear cadence, but never the 16-bit phase.
export class NativeProceduralClock {
  constructor(){this.phase=0;this.cadence=0;this.samplePhase=0;}
  advance(){
    this.cadence=(this.cadence+1)>>>0;
    this.phase=(this.phase+1)&65535;
    if((this.cadence&7)===0)this.samplePhase=this.phase;
    return this.samplePhase;
  }
  resetResources(){this.cadence=0;this.samplePhase=this.phase;}
  capture(){return{phase:this.phase,cadence:this.cadence,samplePhase:this.samplePhase};}
}
