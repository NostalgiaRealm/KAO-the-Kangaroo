/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10006cf2 FUN_10006cf2
 * Signature and identifiers may be inferred. Body: 10006cf2-10006d3b
 * Decompiler message: 
 */

int __cdecl FUN_10006cf2(int param_1)

{
  int iVar1;
  bool bVar2;
  
  if (param_1 == -2) {
    DAT_1000a764 = 1;
                    /* WARNING: Could not recover jumptable at 0x10006d0c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    iVar1 = GetOEMCP();
    return iVar1;
  }
  if (param_1 == -3) {
    DAT_1000a764 = 1;
                    /* WARNING: Could not recover jumptable at 0x10006d21. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    iVar1 = GetACP();
    return iVar1;
  }
  bVar2 = param_1 == -4;
  if (bVar2) {
    param_1 = DAT_1000a78c;
  }
  DAT_1000a764 = (uint)bVar2;
  return param_1;
}

