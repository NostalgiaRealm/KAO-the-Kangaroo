/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100067bc FUN_100067bc
 * Signature and identifiers may be inferred. Body: 100067bc-10006803
 * Decompiler message: 
 */

void __cdecl FUN_100067bc(LPVOID param_1)

{
  uint *puVar1;
  
  if (param_1 != (LPVOID)0x0) {
    FUN_10004a73(9);
    puVar1 = (uint *)FUN_10004b27((int)param_1);
    if (puVar1 != (uint *)0x0) {
      FUN_10004b52(puVar1,(uint)param_1);
      FUN_10004ad4(9);
      return;
    }
    FUN_10004ad4(9);
    HeapFree(DAT_1000ac3c,0,param_1);
  }
  return;
}

