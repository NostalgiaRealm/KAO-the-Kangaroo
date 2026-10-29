/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10003775 FUN_10003775
 * Signature and identifiers may be inferred. Body: 10003775-1000379d
 * Decompiler message: 
 */

byte __cdecl FUN_10003775(uint param_1)

{
  if (DAT_10009540 <= param_1) {
    return 0;
  }
  return *(byte *)((&DAT_10009440)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 0x40;
}

