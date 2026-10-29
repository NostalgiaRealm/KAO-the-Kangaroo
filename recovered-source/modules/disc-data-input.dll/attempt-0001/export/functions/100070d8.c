/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100070d8 FUN_100070d8
 * Signature and identifiers may be inferred. Body: 100070d8-10007108
 * Decompiler message: 
 */

undefined4 __cdecl FUN_100070d8(FILE *param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0xffffffff;
  if ((param_1->_flag & 0x40) == 0) {
    FUN_100037bd((uint)param_1);
    uVar1 = __fclose_lk(param_1);
    FUN_1000380f((uint)param_1);
  }
  else {
    param_1->_flag = 0;
  }
  return uVar1;
}

