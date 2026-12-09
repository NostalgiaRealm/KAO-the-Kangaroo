/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 100096a1 gap_routine_100096a1
 * Signature and identifiers may be inferred. Body: 100096a1-100096bc
 * Decompiler message: 
 */

undefined4 gap_routine_100096a1(int param_1)

{
  uint uVar1;
  
  uVar1 = param_1 + 0xfU & 0xfffffff0;
  if (uVar1 < 0x781) {
    DAT_10020904 = uVar1;
    return 1;
  }
  return 0;
}

