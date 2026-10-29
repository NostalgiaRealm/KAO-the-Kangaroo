/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 100038ac FUN_100038ac
 * Signature and identifiers may be inferred. Body: 100038ac-100038da
 * Decompiler message: 
 */

void __cdecl FUN_100038ac(uint param_1)

{
  if ((0x10007217 < param_1) && (param_1 < 0x10007479)) {
    FUN_10002187(((int)(param_1 + 0xefff8de8) >> 5) + 0x1c);
    return;
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x20));
  return;
}

