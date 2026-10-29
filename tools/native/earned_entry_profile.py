"""Validate a Level12 earned-entry capture profile without opening Wine."""
import hashlib,json,struct
from pathlib import Path

def load_profile(root,path):
    profile=json.loads(Path(path).read_text())
    if profile.get('schema')!=1 or profile.get('scene')!='level.12' or profile.get('mapIndex')!=11 or profile.get('difficulty')!=2:
        raise ValueError('Only the earned Normal Level12 profile is supported')
    def evidence_file(key):
        relative=profile.get(key,'')
        if not isinstance(relative,str) or not relative.startswith('evidence/browser/'):
            raise ValueError('Expected project-local earned browser evidence')
        result=(root/relative).resolve()
        if not result.is_relative_to((root/'evidence/browser').resolve()):raise ValueError('Evidence path escaped browser records')
        return result
    save=evidence_file('save');payload=save.read_bytes()
    if len(payload)!=profile.get('saveBytes') or hashlib.sha256(payload).hexdigest()!=profile.get('saveSha256'):
        raise ValueError('Earned save identity mismatch')
    if len(payload)<52 or len(payload)%4 or payload[:16]!=b'[kao] Save Game\n' or sum(struct.unpack('<'+'I'*(len(payload)//4),payload))&0xffffffff:
        raise ValueError('Invalid original native save')
    version,flags,current=struct.unpack_from('<IHH',payload,16)
    coins,gloves,lives=struct.unpack_from('<HBB',payload,28)
    if version!=4 or flags!=(31|(1<<14)) or current!=11:raise ValueError('Save is not uncheated Normal Level12 selection')
    offset=32
    for index in range(31):
        if offset+36>len(payload):raise ValueError('Truncated original level record')
        fields=struct.unpack_from('<9I',payload,offset);offset+=36
        if index==current and not fields[0]:raise ValueError('Selected native level is locked')
        if any(count>256 for count in fields[7:9]):raise ValueError('Invalid original item bitmap')
        offset+=4*sum((count+31)//32 for count in fields[7:9])
    if offset+20>len(payload):raise ValueError('Truncated native vehicle records')
    expected={'health':100,'coins':coins,'lives':lives}
    if profile.get('inventory')!=expected:raise ValueError('Profile inventory differs from earned save')
    summary_path=evidence_file('completionSummary');summary_bytes=summary_path.read_bytes()
    if hashlib.sha256(summary_bytes).hexdigest()!=profile.get('completionSummarySha256'):raise ValueError('Completion receipt changed')
    summary=json.loads(summary_bytes)
    if summary.get('scope')!='Actual original-exit world map and ordinary named save; read-only export, no storage/state injection.' or summary.get('mode')!='worldmap':
        raise ValueError('Actual completion receipt required')
    if summary.get('nativeSave')!={'bytes':len(payload),'sha256':profile['saveSha256']} or summary.get('map',{}).get('sceneId')!='level.12' or summary.get('map',{}).get('selected')!=11:
        raise ValueError('Completion receipt and next scene disagree')
    campaign=summary.get('campaign',{});map_inventory=summary['map'].get('inventory',{})
    if campaign.get('cheated') is not False or campaign.get('currentLevel')!=11 or campaign.get('difficulty')!=2 or any(map_inventory.get(k)!=expected[k] for k in ('coins','lives')):
        raise ValueError('Completion campaign or inventory disagrees')
    return profile,save,payload
