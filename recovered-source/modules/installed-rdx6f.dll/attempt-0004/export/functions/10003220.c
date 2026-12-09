/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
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

