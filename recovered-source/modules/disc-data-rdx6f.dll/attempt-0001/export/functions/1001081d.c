/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1001081d FUN_1001081d
 * Signature and identifiers may be inferred. Body: 1001081d-1001084d
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1001081d(int *param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0xffffffff;
  if ((*(byte *)(param_1 + 3) & 0x40) == 0) {
    FUN_1000bf85((uint)param_1);
    uVar1 = FUN_1001084e(param_1);
    FUN_1000bfd7((uint)param_1);
  }
  else {
    param_1[3] = 0;
  }
  return uVar1;
}

