/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000492d FUN_1000492d
 * Signature and identifiers may be inferred. Body: 1000492d-10004968
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000492d(int param_1)

{
  int iVar1;
  
  DAT_1000ac3c = HeapCreate((uint)(param_1 == 0),0x1000,0);
  if (DAT_1000ac3c != (HANDLE)0x0) {
    iVar1 = FUN_10004ae9();
    if (iVar1 != 0) {
      return 1;
    }
    HeapDestroy(DAT_1000ac3c);
  }
  return 0;
}

