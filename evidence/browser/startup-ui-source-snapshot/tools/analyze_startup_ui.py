#!/usr/bin/env python3
"""Compare retained front-end frames; no live process or product mutations."""
from pathlib import Path
import hashlib, json
from PIL import Image, ImageChops, ImageStat

root=Path(__file__).resolve().parents[1]
native=root/'evidence/reference/startup-ui32-20261025-c'
report=json.loads((native/'report.json').read_text())
samples=[r for r in report['frames'] if r['file'].startswith('startup-') and r['fadeMode'] in (1,2)]
errors=[abs(r['fadeAlpha']-(255-r['tick']*255//240 if r['fadeMode']==1 else r['tick']*255//240)) for r in samples]
assert len(samples)==41 and max(errors)==0
paths=[native/'loading-000.png',root/'evidence/browser/startup-ui-loading.png']
images=[Image.open(p).convert('RGB') for p in paths]
assert all(im.size==(640,480) for im in images)
mean=ImageStat.Stat(ImageChops.difference(*images)).mean
result={'scope':'Read-only retained native32/browser image comparison. No native AV, matching menu actor pose, or pixel-identical claim. No acceptance threshold is assigned to the descriptive RGB error.',
        'titusFade':{'samples':len(samples),'maximumAlphaByteError':max(errors),'formula':'fade1:255-floor(tick*255/240); fade2:floor(tick*255/240)'},
        'loading':{'size':[640,480],'meanAbsoluteRGBByteError':mean,
                   'files':[{'path':str(p.relative_to(root)),'sha256':hashlib.sha256(p.read_bytes()).hexdigest()}for p in paths]},
        'nativeCloneFilesRestored':report['restored']}
(root/'evidence/browser/startup-ui-native-comparison.json').write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps(result,indent=2))
