import importlib.util
from pathlib import Path
import unittest
import json,subprocess,tempfile,sys
import numpy as np
from scipy.signal import resample_poly, butter, sosfilt
spec=importlib.util.spec_from_file_location('audio_parity',Path(__file__).resolve().parents[1]/'tools/analyze_audio_parity.py')
a=importlib.util.module_from_spec(spec);spec.loader.exec_module(a)
class AudioParityAnalysis(unittest.TestCase):
 def source(self,seconds,rate=22050):
  random=np.random.default_rng(734);x=sosfilt(butter(3,3000,fs=rate,output='sos'),random.normal(0,.08,(round(seconds*rate),2)),axis=0)
  return x
 def test_resampling_alignment_and_known_stereo_gain(self):
  source=self.source(8);converted=resample_poly(source,320,147,axis=0);capture=np.r_[np.zeros((11040,2)),converted*.130767553892022]
  row=a.analyze_window(source,22050,capture,48000,3,5,'isolated-music')
  self.assertTrue(row['isolatedGainEligible']);self.assertLess(abs(row['sourceStartSeconds']-2.77),1/48000)
  self.assertLess(abs(row['gainDb']+17.67),.01);self.assertGreater(row['correlation'],.999)
 def test_short_cue_found_inside_padded_key_window(self):
  source=self.source(.08);converted=resample_poly(source,320,147,axis=0);capture=np.zeros((48000,2));capture[13440:13440+len(converted)]=converted*.42
  row=a.analyze_window(source,22050,capture,48000,0,1,'isolated-effect')
  self.assertTrue(row['isolatedGainEligible']);self.assertLess(abs(row['captureStartSeconds']-.28),1/48000);self.assertAlmostEqual(row['gain'],.42,places=4)
 def test_mixed_music_never_earns_isolated_gain_pass(self):
  source=self.source(8);capture=source*.3+np.random.default_rng(42).normal(0,.01,source.shape)
  row=a.analyze_window(source,22050,capture,22050,2,4,'mixed-music')
  self.assertFalse(row['isolatedGainEligible']);self.assertGreater(row['residualRms'],0)
 def test_loop_boundary_matches_without_inventing_source_position(self):
  source=self.source(3);capture=np.tile(source,(3,1))*.2
  row=a.analyze_window(source,22050,capture,22050,2.5,4.5,'isolated-music',loop=True)
  self.assertTrue(row['isolatedGainEligible']);self.assertLess(abs(row['sourceStartSeconds']-2.5),1/8000)
 def test_named_effect_phase_with_unrelated_output_is_mixed(self):
  root=Path(__file__).resolve().parents[1]
  with tempfile.TemporaryDirectory() as directory:
   d=Path(directory);report=d/'report.json';out=d/'manifest.json'
   row={'wallMs':2000,'settings':{'masterVolume':1,'musicVolume':0,'effectsVolume':1},'voices':[{'url':'/assets/audio/waves.win/engine/sfx_test.wav','output':True,'rawVolume':1},{'url':'/assets/audio/waves.win/charact/splash.wav','output':True,'rawVolume':.91}]}
   report.write_text(json.dumps({'target':'menu','audio':{'startWallMs':0},'phases':[{'name':'sound-preview-1','start':{**row,'wallMs':1000},'end':{**row,'wallMs':5000}}],'samples':[row],'actions':[]}))
   subprocess.run([sys.executable,str(root/'tools/prepare_audio_parity_manifest.py'),'--browser',str(report),'--output',str(out)],check=True,capture_output=True)
   observation=json.loads(out.read_text())['observations'][0]
   self.assertEqual(observation['kind'],'mixed-effect')
   self.assertEqual(observation['sourceIdentityEvidence']['otherObservedOutputSamplesInWindow'],['charact/splash'])
if __name__=='__main__':unittest.main()
