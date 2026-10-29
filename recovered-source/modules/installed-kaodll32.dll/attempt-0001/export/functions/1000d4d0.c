/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000d4d0 getSystemCP
 * Signature and identifiers may be inferred. Body: 1000d4d0-1000d51c
 * Decompiler message: 
 */

/* Library Function - Single Match
    _getSystemCP
   
   Library: Visual Studio 1998 Release */

int __cdecl getSystemCP(int param_1)

{
  int iVar1;
  bool bVar2;
  
  if (param_1 == -2) {
    DAT_10016e3c = 1;
                    /* WARNING: Could not recover jumptable at 0x1000d4ed. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    iVar1 = GetOEMCP();
    return iVar1;
  }
  if (param_1 == -3) {
    DAT_10016e3c = 1;
                    /* WARNING: Could not recover jumptable at 0x1000d502. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    iVar1 = GetACP();
    return iVar1;
  }
  bVar2 = param_1 == -4;
  if (bVar2) {
    param_1 = DAT_10016940;
  }
  DAT_10016e3c = (uint)bVar2;
  return param_1;
}

