/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 100047b0 FUN_100047b0
 * Signature and identifiers may be inferred. Body: 100047b0-100047f0
 * Decompiler message: 
 */

void __cdecl FUN_100047b0(int param_1,undefined4 *param_2,undefined4 *param_3)

{
  if (param_2 != (undefined4 *)0x0) {
    *param_2 = *(undefined4 *)(&DAT_10028db0 + param_1 * 0x2fc4);
  }
  if (param_3 != (undefined4 *)0x0) {
    *param_3 = *(undefined4 *)(&DAT_10028dac + param_1 * 0x2fc4);
  }
  return;
}

