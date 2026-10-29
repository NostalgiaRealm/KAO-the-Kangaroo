/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10005070 FUN_10005070
 * Signature and identifiers may be inferred. Body: 10005070-100050a0
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10005070(FILE *param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0xffffffff;
  if ((param_1->_flag & 0x40) == 0) {
    FUN_1000385a((uint)param_1);
    uVar1 = __fclose_lk(param_1);
    FUN_100038ac((uint)param_1);
  }
  else {
    param_1->_flag = 0;
  }
  return uVar1;
}

