/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 100038db FUN_100038db
 * Signature and identifiers may be inferred. Body: 100038db-100038fd
 * Decompiler message: 
 */

void __cdecl FUN_100038db(int param_1,int param_2)

{
  if (param_1 < 0x14) {
    FUN_10002187(param_1 + 0x1c);
    return;
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)(param_2 + 0x20));
  return;
}

