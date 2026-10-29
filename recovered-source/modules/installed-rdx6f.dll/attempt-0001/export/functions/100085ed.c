/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100085ed FUN_100085ed
 * Signature and identifiers may be inferred. Body: 100085ed-10008649
 * Decompiler message: 
 */

undefined4 __cdecl FUN_100085ed(int param_1)

{
  undefined **ppuVar1;
  
  DAT_100e068c = HeapCreate((uint)(param_1 == 0),0x1000,0);
  if (DAT_100e068c != (HANDLE)0x0) {
    DAT_100e069c = FUN_100084a5();
    if (DAT_100e069c == 3) {
      ppuVar1 = (undefined **)FUN_100087c4(0x3f8);
    }
    else {
      if (DAT_100e069c != 2) {
        return 1;
      }
      ppuVar1 = FUN_1000972d();
    }
    if (ppuVar1 != (undefined **)0x0) {
      return 1;
    }
    HeapDestroy(DAT_100e068c);
  }
  return 0;
}

