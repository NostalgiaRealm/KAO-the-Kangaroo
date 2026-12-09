/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10004b36 FUN_10004b36
 * Signature and identifiers may be inferred. Body: 10004b36-10004b63
 * Decompiler message: 
 */

int __cdecl FUN_10004b36(int *param_1)

{
  int iVar1;
  
  iVar1 = FUN_10004b64(param_1);
  if (iVar1 != 0) {
    return -1;
  }
  if ((*(byte *)((int)param_1 + 0xd) & 0x40) != 0) {
    iVar1 = FUN_100050ed(param_1[4]);
    return -(uint)(iVar1 != 0);
  }
  return 0;
}

