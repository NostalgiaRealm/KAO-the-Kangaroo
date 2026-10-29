/** Validate captured sound positions before restoring a detached scene.
 * Physical voice owners/lifetime remain outside the CPU model. */
export function validateCampaignProxyAudioContext(events,snapshot){
  if(!events.proxySoundBounds)return;
  const expected=events.proxySoundBounds.capture().map(([name])=>name).sort();
  const rows=snapshot?.proxySoundBounds;
  if(!Array.isArray(rows))throw Error('Fresh captured proxy sound bounds required');
  const names=[];
  for(const row of rows){
    if(!Array.isArray(row)||row.length!==2||typeof row[0]!=='string')throw Error('Invalid captured proxy sound bounds');
    const [name,bounds]=row;names.push(name);
    if(!bounds||!['min','max'].every(k=>Array.isArray(bounds[k])&&bounds[k].length===3&&bounds[k].every(Number.isFinite))||bounds.min.some((v,i)=>v>bounds.max[i]))throw Error('Invalid captured proxy sound bounds');
  }
  if(JSON.stringify(names.sort())!==JSON.stringify(expected))throw Error('Captured proxy sound owner inventory differs');
}
