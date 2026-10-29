/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 100014ac FUN_100014ac
 * Signature and identifiers may be inferred. Body: 100014ac-100014f9
 * Decompiler message: 
 */

int * __cdecl FUN_100014ac(uint *param_1)

{
  int *piVar1;
  
  if (param_1 <= DAT_10007154) {
    FUN_10002126(9);
    piVar1 = FUN_10002530(param_1);
    FUN_10002187(9);
    if (piVar1 != (int *)0x0) {
      return piVar1;
    }
  }
  if (param_1 == (uint *)0x0) {
    param_1 = (uint *)0x1;
  }
  piVar1 = HeapAlloc(DAT_10009570,0,(int)param_1 + 0xfU & 0xfffffff0);
  return piVar1;
}

