/**0046d2f0's26-byte archive, represented without native pointer/ABI details.
 * The containing scene archive owns logical time. Health, animation, speed,
 * particle handles and random state are deliberately absent from this block. */
export function captureNativePlayerArchive(player){
 return {position:{...player.position},angles:[player.pitchUnits??0,player.yawUnits,player.rollUnits??0].map(n=>n&65535),gloves:player.gloves,cameraInvertY:player.cameraInvertY??0};
}
export function restoreNativePlayerArchive(player,snapshot,{restoreGloves=true,animation=player.readyAnimation}={}){
 if(restoreGloves)player.gloves=snapshot.gloves;
 //60600 clears pitch/roll/gloves and draws the next idle delay from the live
 //random stream. Only yaw survives the three archived angle shorts.
 player.reset(snapshot.position,snapshot.angles[1],animation);
 player.cameraInvertY=snapshot.cameraInvertY;
 return player;
}
