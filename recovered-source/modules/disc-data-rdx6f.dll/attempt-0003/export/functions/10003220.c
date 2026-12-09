/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10003220 gap_routine_10003220
 * Signature and identifiers may be inferred. Body: 10003220-10003240
 * Decompiler message: 
 */

uint gap_routine_10003220(uint param_1)

{
  if ((param_1 & 0x400) != 0) {
    return 0x10;
  }
  if ((param_1 & 0x200) != 0) {
    return 0x18;
  }
  return param_1 >> 3 & 0x20;
}

