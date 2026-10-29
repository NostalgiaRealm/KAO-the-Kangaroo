"""Optional external route strategy; no engine/X/process imports or writes.

The radial/retreat route translates observed_boss01_repeat_controller.mjs.
Fresh-entry admission and early-arming abort are additional capture policies,
not native game rules or a claim that the proposed native route is safe.
Input poses/targets use prepared [native X,Y,-Z]; yaw remains native uint16.
"""
import math


class ObservedBoss01Radial:
    def __init__(self, *, target_hits=1, max_ticks=1500, fresh_entry=True):
        self.target_hits, self.max_ticks = target_hits, max_ticks
        self.fresh_entry = fresh_entry
        self.phase, self.target = 'retreat', None
        self.start_tick, self.last_tick = None, None
        self.previous_anvil_state = None

    def stop(self, reason, success=False):
        return dict(done=True, reason=reason, success=success, held=[], keys=[],
                    phase=self.phase, target=self.target)

    def update(self, observation):
        tick, state = observation.get('tick'), observation.get('state')
        actors = observation.get('actors', [])
        boss = next((a for a in actors if a.get('specialType') == 6), None)
        anvil = next((a for a in actors if a.get('specialType') == 5), None)
        origin = anvil.get('origin') if anvil else None
        if type(tick) is not int or not state or not origin or not boss:
            return self.stop('missing detached radial observation')
        finite = [state.get(k) for k in ('x', 'y', 'z', 'yawUnits', 'health')]
        finite += [boss.get('cooldown'), observation.get('hits')]
        finite += [p.get(k) for p in (origin, boss.get('position', {}), anvil.get('position', {}))
                   for k in ('x', 'y', 'z')]
        if any(not isinstance(v, (int, float)) or not math.isfinite(v) for v in finite):
            return self.stop('invalid detached radial pose/cooldown')
        first = self.start_tick is None
        if first:
            self.start_tick = tick
        if self.last_tick is not None and not 0 <= tick - self.last_tick <= 32:
            return self.stop('clock gap/rewind')
        self.last_tick = tick
        if observation['hits'] >= self.target_hits:
            return self.stop('accepted hit observed', True)
        if state['health'] <= 0 or state['y'] < -450:
            return self.stop('health/floor guard')
        if tick - self.start_tick > self.max_ticks:
            return self.stop('bounded trial expired')
        bx, bz = boss['position']['x'] - origin['x'], boss['position']['z'] - origin['z']
        length = math.hypot(bx, bz) or 1
        px, pz = state['x'] - origin['x'], state['z'] - origin['z']

        # Fresh native entry is state1, not the state8 awaited after a drop.
        # Refuse an ambiguous initial cycle rather than steering from it.
        if first and self.fresh_entry:
            home = all(anvil['position'][k] == origin[k] for k in ('x', 'y', 'z'))
            fresh = anvil.get('state') == 1 and anvil.get('wait') == -1 and anvil.get('fade') == -1
            reset = anvil.get('state') == 8
            if not (home and (fresh or reset) and boss.get('state') == 1
                    and boss['cooldown'] <= 0 and length > 260 and observation['hits'] == 0):
                return self.stop('fresh radial admission not satisfied')
            self.phase = 'lure'

        # Only an already observed trap/chase may start a new drop. This is
        # deliberately conservative when chase and arming first appear together.
        # An existing armed/fading anvil at a repeat-trace start is not a new arm.
        new_arm = anvil.get('state') == 0x40 and self.previous_anvil_state not in (None, 0x40)
        if new_arm and (self.phase != 'trap' or boss.get('state') not in (2, 4)):
            return self.stop('anvil armed before aligned trap/chase')
        self.previous_anvil_state = anvil.get('state')

        if self.phase == 'retreat':
            if self.target is None:
                self.target = [origin['x'] - bx / length * 300, origin['z'] - bz / length * 300]
            if anvil['state'] == 8 and boss['state'] == 1 and boss['cooldown'] <= 0 and length > 260:
                self.phase = 'lure'
        if self.phase == 'lure':
            current, desired = math.atan2(pz, px), math.atan2(bz, bx)
            diff = math.atan2(math.sin(desired - current), math.cos(desired - current))
            theta = current + max(-.5, min(.5, diff))
            radius = 180 if abs(diff) > .5 else 140
            self.target = [origin['x'] + math.cos(theta) * radius, origin['z'] + math.sin(theta) * radius]
            if boss['state'] in (2, 4) and anvil['state'] != 0x40:
                self.phase, self.target = 'trap', [origin['x'], origin['z']]
        if self.phase == 'trap' and anvil['state'] == 0x40:
            self.phase = 'dodge'
            self.target = [origin['x'] - bx / length * 120, origin['z'] - bz / length * 120]
        if self.phase == 'dodge' and anvil['state'] == 8:
            self.phase = 'retreat'
            self.target = [origin['x'] - bx / length * 300, origin['z'] - bz / length * 300]
        attacking = boss['state'] == 0x41 and boss['slot'] != 4
        target = [boss['position']['x'], boss['position']['z']] if attacking else self.target
        dx, dz = target[0] - state['x'], target[1] - state['z']
        distance = math.hypot(dx, dz)
        desired = math.floor(math.atan2(-dx, dz) * 32768 / math.pi + .5) & 65535
        delta = (desired - state['yawUnits'] + 32768) % 65536 - 32768
        keys = []
        if abs(delta) > 650 and distance > 10:
            keys.append('turnLeft' if delta < 0 else 'turnRight')
        if distance > (55 if attacking else 18) and abs(delta) < 4096:
            keys.append('forward')
        if attacking and distance < 100 and abs(delta) < 4096:
            keys.append('punch')
        return dict(done=False, held=keys, keys=keys, phase=self.phase,
                    target=list(target), distance=distance, attacking=attacking, delta=delta)
