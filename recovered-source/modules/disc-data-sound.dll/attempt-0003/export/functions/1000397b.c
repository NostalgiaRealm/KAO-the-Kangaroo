/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 1000397b FUN_1000397b
 * Signature and identifiers may be inferred. Body: 1000397b-100039d3
 * Decompiler message: 
 */

int __cdecl FUN_1000397b(LPSTR param_1,WCHAR param_2)

{
  int iVar1;
  bool bVar2;
  
  InterlockedIncrement((LONG *)&DAT_100081cc);
  bVar2 = DAT_100081c8 != 0;
  if (bVar2) {
    InterlockedDecrement((LONG *)&DAT_100081cc);
    FUN_10002126(0x13);
  }
  iVar1 = FUN_100039d4(param_1,param_2);
  if (bVar2) {
    FUN_10002187(0x13);
  }
  else {
    InterlockedDecrement((LONG *)&DAT_100081cc);
  }
  return iVar1;
}

