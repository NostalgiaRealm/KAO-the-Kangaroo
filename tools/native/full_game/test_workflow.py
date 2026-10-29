"""Focused integrity tests; never invokes Ghidra, Wine or a game executable."""
import json
from pathlib import Path
import tempfile
import unittest

import pefile

from workflow import ROOT, assert_sources, digest, mapped_image_to_pe, owned_output, selected_modules, tree_manifest
from verify_exports import merge, intersect, subtract, size, address_value, verify_requested_edits


class IntegrityChecks(unittest.TestCase):
    def test_zero_exit_partial_recovery_is_not_accepted(self):
        with tempfile.TemporaryDirectory() as directory:
            attempt = Path(directory)
            manifest = attempt / 'reviewed-entries.tsv'
            manifest.write_text('address\tname\tevidence\n00401000\tone\tcall\n00402000\ttwo\tcall\n')
            sha = digest(manifest)
            (attempt / 'reviewed-recovery.tsv').write_text(
                'address\tstatus\tinput_sha256\tmanifest_sha256\n00401000\tcreated\tinput\t' + sha + '\n')
            (attempt / 'console.log').write_text('ERROR REPORT SCRIPT ERROR: reviewed entry failed\n')
            job = {'attempt_path': str(attempt), 'exit_code': 0,
                   'reviewed_entries': {'snapshot': str(manifest), 'sha256': sha}}
            errors = verify_requested_edits(job, {'input_sha256': 'input'})
            self.assertTrue(any('ghidra_reported_script_error' in error for error in errors))
            incomplete = next(error for error in errors if 'incomplete_reviewed_audit' in error)
            self.assertEqual(incomplete['missing'], ['00402000'])

    def test_dos_segment_aliases_map_to_original_linear_offsets(self):
        self.assertEqual(address_value('1000:0000'), 0x10000)
        self.assertEqual(address_value('0fff:0010'), 0x10000)
        self.assertEqual(address_value('0000:0100'), 0x100)

    def test_coverage_partition_with_embedded_data_and_overlapping_bodies(self):
        executable = [(100, 200), (250, 300)]
        instructions = [(100, 130), (125, 145), (180, 200), (250, 260)]
        defined_data = [(140, 160), (270, 280)]
        code = intersect(executable, instructions)
        data = subtract(intersect(executable, defined_data), instructions)
        unknown = subtract(subtract(executable, instructions), defined_data)
        self.assertEqual(code, [(100, 145), (180, 200), (250, 260)])
        self.assertEqual(data, [(145, 160), (270, 280)])
        self.assertEqual(unknown, [(160, 180), (260, 270), (280, 300)])
        self.assertEqual(size(code) + size(data) + size(unknown), size(executable))
        self.assertEqual(merge(code + data + unknown), executable)

    def test_wrapper_excluded_and_distinct_renderer_versions_retained(self):
        inventory = json.loads((ROOT / 'evidence/native/full-game-decompilation-inventory-20261026.json').read_text())
        items = selected_modules(inventory)
        self.assertEqual(len(items), 7)
        self.assertFalse(any('ddraw' in item['id'] for item in items))
        renderers = [item for item in items if item['id'].endswith('rdx6f.dll')]
        self.assertEqual(len(renderers), 2)
        self.assertNotEqual(renderers[0]['source_sha256'], renderers[1]['source_sha256'])

    def test_output_cannot_target_source_or_project_root(self):
        for path in [ROOT, ROOT.parent, Path('/tmp'), Path('/home/rick/Games')]:
            with self.assertRaises(ValueError): owned_output(path)
        self.assertEqual(owned_output(ROOT / 'recovered-source'), ROOT / 'recovered-source')

    def test_preservation_detects_original_or_snapshot_changes(self):
        with tempfile.TemporaryDirectory() as directory:
            base = Path(directory)
            source, copied = base / 'original', base / 'input'
            source.write_bytes(b'original'); copied.write_bytes(b'original')
            old, snapshot = base / 'old-project', base / 'snapshot'
            old.mkdir(); snapshot.mkdir()
            (old / 'program').write_bytes(b'analysis'); (snapshot / 'program').write_bytes(b'analysis')
            corpus = {'modules': [{'source_path': str(source), 'source_sha256': digest(source), 'input_path': str(copied), 'input_sha256': digest(copied)}],
                      'existing_project': {'source': str(old), 'snapshot': str(snapshot), 'files': tree_manifest(old)}}
            assert_sources(corpus)
            source.write_bytes(b'modified')
            with self.assertRaises(ValueError): assert_sources(corpus)
            source.write_bytes(b'original')
            (snapshot / 'program').write_bytes(b'modified')
            with self.assertRaises(ValueError): assert_sources(corpus)

    def test_derived_runtime_view_preserves_every_mapped_section_byte(self):
        raw = (ROOT / 'evidence/reference/Kaodll32-live.bin').read_bytes()
        rebuilt, sections = mapped_image_to_pe(raw)
        pe = pefile.PE(data=rebuilt, fast_load=True)
        self.assertEqual(pe.OPTIONAL_HEADER.ImageBase, 0x10000000)
        self.assertNotEqual(rebuilt, raw)
        for section in sections:
            start, length = section['rva'], section['mapped_bytes']
            self.assertEqual(pe.get_data(start, length), raw[start:start + length])
        with self.assertRaises(ValueError): mapped_image_to_pe(raw[:-1])


if __name__ == '__main__':
    unittest.main()
