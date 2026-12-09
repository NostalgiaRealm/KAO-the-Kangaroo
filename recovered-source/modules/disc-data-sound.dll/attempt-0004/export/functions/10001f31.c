/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10001f31 FUN_10001f31
 * Signature and identifiers may be inferred. Body: 10001f31-10001f61
 * Decompiler message: 
 */

void __cdecl FUN_10001f31(uint param_1,int param_2,int *param_3,int *param_4)

{
  do {
    if (param_2 < 1) {
      return;
    }
    param_2 = param_2 + -1;
    FUN_10001efc(param_1,param_3,param_4);
  } while (*param_4 != -1);
  return;
}

