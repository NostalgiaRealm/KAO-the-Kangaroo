/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10003889 FUN_10003889
 * Signature and identifiers may be inferred. Body: 10003889-100038ab
 * Decompiler message: 
 */

void __cdecl FUN_10003889(int param_1,int param_2)

{
  if (param_1 < 0x14) {
    FUN_10002126(param_1 + 0x1c);
    return;
  }
  EnterCriticalSection((LPCRITICAL_SECTION)(param_2 + 0x20));
  return;
}

