/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 1000385a FUN_1000385a
 * Signature and identifiers may be inferred. Body: 1000385a-10003888
 * Decompiler message: 
 */

void __cdecl FUN_1000385a(uint param_1)

{
  if ((0x10007217 < param_1) && (param_1 < 0x10007479)) {
    FUN_10002126(((int)(param_1 + 0xefff8de8) >> 5) + 0x1c);
    return;
  }
  EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x20));
  return;
}

