/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 100021da FUN_100021da
 * Signature and identifiers may be inferred. Body: 100021da-10002204
 * Decompiler message: 
 */

uint __cdecl FUN_100021da(int param_1)

{
  uint uVar1;
  
  uVar1 = DAT_1000956c;
  while( true ) {
    if (DAT_1000956c + DAT_10009568 * 0x14 <= uVar1) {
      return 0;
    }
    if ((uint)(param_1 - *(int *)(uVar1 + 0xc)) < 0x100000) break;
    uVar1 = uVar1 + 0x14;
  }
  return uVar1;
}

