/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000ca31 FUN_1000ca31
 * Signature and identifiers may be inferred. Body: 1000ca31-1000ca7a
 * Decompiler message: 
 */

int __cdecl FUN_1000ca31(int param_1)

{
  int iVar1;
  bool bVar2;
  
  if (param_1 == -2) {
    DAT_100ded2c = 1;
                    /* WARNING: Could not recover jumptable at 0x1000ca4b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    iVar1 = GetOEMCP();
    return iVar1;
  }
  if (param_1 == -3) {
    DAT_100ded2c = 1;
                    /* WARNING: Could not recover jumptable at 0x1000ca60. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    iVar1 = GetACP();
    return iVar1;
  }
  bVar2 = param_1 == -4;
  if (bVar2) {
    param_1 = DAT_100ded78;
  }
  DAT_100ded2c = (uint)bVar2;
  return param_1;
}

