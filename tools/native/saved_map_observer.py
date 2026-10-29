"""Read the loaded WorldMap save context used by original004af120.

Player globals such as00566080 are not initialized on the Continue map.
This observer keeps map acceptance bound to the unchanged save's actual header
and31 unlock records, then leaves gameplay inventory validation to scene entry.
"""
import struct


def expected_map(payload):
    if len(payload) < 52 or len(payload) % 4 or payload[:16] != b'[kao] Save Game\n':
        raise ValueError('Invalid native save shape')
    if sum(struct.unpack('<' + 'I' * (len(payload) // 4), payload)) & 0xffffffff:
        raise ValueError('Native save checksum differs')
    version, flags, selected = struct.unpack_from('<IHH', payload, 16)
    count = flags & 0x1fff
    if version != 4 or count != 31 or selected >= count:
        raise ValueError('Unsupported native save header')
    coins, gloves, lives = struct.unpack_from('<HBB', payload, 28)
    unlocked = []
    offset = 32
    for index in range(count):
        if offset + 36 > len(payload):
            raise ValueError('Truncated native level record')
        fields = struct.unpack_from('<9I', payload, offset)
        if any(value > 256 for value in fields[7:9]):
            raise ValueError('Invalid native item bitmap size')
        unlocked.append(fields[0])
        offset += 36 + 4 * sum((value + 31) // 32 for value in fields[7:9])
    if offset + 20 != len(payload):
        raise ValueError('Unexpected native vehicle trailer size')
    return {'levelCount': count, 'selected': selected, 'difficulty': 1 << (flags >> 14),
            'cheated': (flags >> 13) & 1, 'coins': coins, 'gloves': gloves,
            'lives': lives, 'loadedSlot': 0, 'unlocked': unlocked}


def read_saved_map(read):
    count = read(0x6473C0, 'I')
    result = {'levelCount': count, 'selected': read(0x6473C4, 'I'),
              'difficulty': read(0x4D2D48, 'I'), 'cheated': read(0x647340, 'I'),
              'coins': read(0x644DD8, 'H'), 'gloves': read(0x647344, 'B'),
              'lives': read(0x644F74, 'B'), 'loadedSlot': read(0x644F70, 'i')}
    # Refuse arbitrary process-memory ranges before following the record count.
    result['unlocked'] = [read(0x645264 + index * 0x110, 'I') for index in range(31)] if count == 31 else None
    return result


def validate_saved_map(actual, expected):
    mismatches = {key: {'expected': value, 'actual': actual.get(key)}
                  for key, value in expected.items() if actual.get(key) != value}
    if mismatches:
        raise RuntimeError(f'Loaded native map differs from genuine save: {mismatches}')
    return True
