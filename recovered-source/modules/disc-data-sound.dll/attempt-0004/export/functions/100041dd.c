/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 100041dd FUN_100041dd
 * Signature and identifiers may be inferred. Body: 100041dd-10004226
 * Decompiler message: 
 */

int __cdecl FUN_100041dd(int param_1)

{
  int iVar1;
  bool bVar2;
  
  if (param_1 == -2) {
    DAT_10008044 = 1;
                    /* WARNING: Could not recover jumptable at 0x100041f7. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    iVar1 = GetOEMCP();
    return iVar1;
  }
  if (param_1 == -3) {
    DAT_10008044 = 1;
                    /* WARNING: Could not recover jumptable at 0x1000420c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    iVar1 = GetACP();
    return iVar1;
  }
  bVar2 = param_1 == -4;
  if (bVar2) {
    param_1 = DAT_10008078;
  }
  DAT_10008044 = (uint)bVar2;
  return param_1;
}

