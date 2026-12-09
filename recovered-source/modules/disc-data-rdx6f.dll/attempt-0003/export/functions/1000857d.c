/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000857d FUN_1000857d
 * Signature and identifiers may be inferred. Body: 1000857d-100085d9
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000857d(int param_1)

{
  undefined **ppuVar1;
  
  DAT_100e06ac = HeapCreate((uint)(param_1 == 0),0x1000,0);
  if (DAT_100e06ac != (HANDLE)0x0) {
    DAT_100e06bc = FUN_10008435();
    if (DAT_100e06bc == 3) {
      ppuVar1 = (undefined **)FUN_10008754(0x3f8);
    }
    else {
      if (DAT_100e06bc != 2) {
        return 1;
      }
      ppuVar1 = FUN_100096bd();
    }
    if (ppuVar1 != (undefined **)0x0) {
      return 1;
    }
    HeapDestroy(DAT_100e06ac);
  }
  return 0;
}

