/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000caa1 FUN_1000caa1
 * Signature and identifiers may be inferred. Body: 1000caa1-1000caea
 * Decompiler message: 
 */

int __cdecl FUN_1000caa1(int param_1)

{
  int iVar1;
  bool bVar2;
  
  if (param_1 == -2) {
    DAT_100ded24 = 1;
                    /* WARNING: Could not recover jumptable at 0x1000cabb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    iVar1 = GetOEMCP();
    return iVar1;
  }
  if (param_1 == -3) {
    DAT_100ded24 = 1;
                    /* WARNING: Could not recover jumptable at 0x1000cad0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    iVar1 = GetACP();
    return iVar1;
  }
  bVar2 = param_1 == -4;
  if (bVar2) {
    param_1 = DAT_100ded70;
  }
  DAT_100ded24 = (uint)bVar2;
  return param_1;
}

