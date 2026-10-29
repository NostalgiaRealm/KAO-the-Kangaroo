/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10003b25 FUN_10003b25
 * Signature and identifiers may be inferred. Body: 10003b25-10003b6c
 * Decompiler message: 
 */

void __cdecl FUN_10003b25(LPVOID param_1)

{
  uint *puVar1;
  
  if (param_1 != (LPVOID)0x0) {
    FUN_10002126(9);
    puVar1 = (uint *)FUN_100021da((int)param_1);
    if (puVar1 != (uint *)0x0) {
      FUN_10002205(puVar1,(uint)param_1);
      FUN_10002187(9);
      return;
    }
    FUN_10002187(9);
    HeapFree(DAT_10009570,0,param_1);
  }
  return;
}

