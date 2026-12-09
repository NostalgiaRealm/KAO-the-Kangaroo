/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100032a2 FUN_100032a2
 * Signature and identifiers may be inferred. Body: 100032a2-100032ef
 * Decompiler message: 
 */

int * __cdecl FUN_100032a2(uint *param_1)

{
  int *piVar1;
  
  if (param_1 <= DAT_1000991c) {
    FUN_10004a73(9);
    piVar1 = FUN_10004e7d(param_1);
    FUN_10004ad4(9);
    if (piVar1 != (int *)0x0) {
      return piVar1;
    }
  }
  if (param_1 == (uint *)0x0) {
    param_1 = (uint *)0x1;
  }
  piVar1 = HeapAlloc(DAT_1000ac3c,0,(int)param_1 + 0xfU & 0xfffffff0);
  return piVar1;
}

