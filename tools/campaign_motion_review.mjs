/** Expected ship sample for exact reviewed object-motion source bytes.
 * A new bundle can reuse an existing implementation; an unknown implementation
 * must be reviewed independently, never guessed from its bundle name. */
const reviewed = Object.freeze({
  cf0c05d0363fa699f8227cd3dd6459de55c1f1f727dbd5e2696e1420df64184b: Object.freeze({
    arithmetic: 'reviewed D7 translation',
    point: Object.freeze([-17945.02197906246,380.1113566204183,146.06289672851562]),
  }),
  '9772b071a273335b18967571705170077511dc650ce9ff95eb5fd734db982747': Object.freeze({
    arithmetic: 'reviewed native PC24 translation',
    point: Object.freeze([-17945.0234375,380.1113586425781,146.06289672851562]),
  }),
});
export function reviewedCampaignMotion(sourceSha256) {
  if (!Object.hasOwn(reviewed, sourceSha256)) throw Error('Unreviewed object-motion source hash');
  return reviewed[sourceSha256];
}
