/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10001fc5 FUN_10001fc5
 * Signature and identifiers may be inferred. Body: 10001fc5-10001fdf
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10001fc5(undefined4 param_1)

{
  int iVar1;
  
  if (DAT_10007e8c != (code *)0x0) {
    iVar1 = (*DAT_10007e8c)(param_1);
    if (iVar1 != 0) {
      return 1;
    }
  }
  return 0;
}

