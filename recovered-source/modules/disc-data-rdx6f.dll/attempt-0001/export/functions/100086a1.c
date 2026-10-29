/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 100086a1 FUN_100086a1
 * Signature and identifiers may be inferred. Body: 100086a1-10008753
 * Decompiler message: 
 */

undefined4 __cdecl FUN_100086a1(uint param_1)

{
  int iVar1;
  undefined **ppuVar2;
  uint uVar3;
  
  uVar3 = param_1;
  if (DAT_100e06bc == 3) {
    if (param_1 < 0x3f9) {
      DAT_100e06a8 = param_1;
      return 1;
    }
  }
  else if (DAT_100e06bc == 2) {
    uVar3 = param_1 + 0xf & 0xfffffff0;
    if (uVar3 < 0x781) {
      DAT_10020904 = uVar3;
      return 1;
    }
  }
  else if ((DAT_100e06bc == 1) && (param_1 != 0)) {
    FUN_10008408(&param_1);
    if ((byte)param_1 < 6) {
      uVar3 = uVar3 + 0xf & 0xfffffff0;
      if ((uVar3 < 0x781) && (ppuVar2 = FUN_100096bd(), ppuVar2 != (undefined **)0x0)) {
        DAT_10020904 = uVar3;
        DAT_100e06bc = 2;
        return 1;
      }
    }
    else if ((uVar3 < 0x3f9) && (iVar1 = FUN_10008754(uVar3), iVar1 != 0)) {
      DAT_100e06a8 = uVar3;
      DAT_100e06bc = 3;
      return 1;
    }
  }
  return 0;
}

