/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10004a93 FUN_10004a93
 * Signature and identifiers may be inferred. Body: 10004a93-10004ab4
 * Decompiler message: 
 */

void __cdecl FUN_10004a93(uint param_1)

{
  LeaveCriticalSection
            ((LPCRITICAL_SECTION)
             ((&DAT_10009440)[(int)param_1 >> 5] + 0xc + (param_1 & 0x1f) * 0x24));
  return;
}

