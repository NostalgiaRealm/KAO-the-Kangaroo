"""Pure argument/output naming for bounded Level11 prediction sensitivity."""
import argparse
import re


def parse_model_cadences(value):
    if not re.fullmatch(r'[0-9]+(?:,[0-9]+)*', value):
        raise argparse.ArgumentTypeError('Model cadences must be comma-separated integers1..16')
    result = [int(part) for part in value.split(',')]
    if any(cadence < 1 or cadence > 16 for cadence in result) or len(set(result)) != len(result):
        raise argparse.ArgumentTypeError('Model cadences must be distinct integers1..16')
    return result


def model_paths(label, observation, section, bundle, cadence):
    if type(cadence) is not int or not 1 <= cadence <= 16:
        raise ValueError('Cadence must be1..16')
    stem = label.removeprefix('earned-')
    prefix = '' if label == 'earned-level11-course1' else stem.removeprefix('level11-') + '-'
    suffix = '' if cadence == 5 else f'-cadence{cadence}'
    return {
        'path': f'evidence/browser/level11-continuation-{prefix}{observation}-{section}-{bundle[6:-3]}{suffix}.json',
        'log': f'evidence/browser/{stem}-{observation}-{section}-model{suffix}.log',
    }


def predictions_pass(cadences, outcomes):
    return bool(cadences) and [item.get('cadence') for item in outcomes] == cadences and all(
        item.get('exitCode') == 0 and item.get('result', {}).get('ok') is True for item in outcomes
    )
