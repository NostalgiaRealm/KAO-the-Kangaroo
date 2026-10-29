/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10001fe0 FUN_10001fe0
 * Signature and identifiers may be inferred. Body: 10001fe0-1000201b
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10001fe0(int param_1)

{
  int iVar1;
  
  DAT_10009570 = HeapCreate((uint)(param_1 == 0),0x1000,0);
  if (DAT_10009570 != (HANDLE)0x0) {
    iVar1 = FUN_1000219c();
    if (iVar1 != 0) {
      return 1;
    }
    HeapDestroy(DAT_10009570);
  }
  return 0;
}

