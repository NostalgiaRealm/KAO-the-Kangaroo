/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10008711 FUN_10008711
 * Signature and identifiers may be inferred. Body: 10008711-100087c3
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10008711(uint param_1)

{
  int iVar1;
  undefined **ppuVar2;
  uint uVar3;
  
  uVar3 = param_1;
  if (DAT_100e069c == 3) {
    if (param_1 < 0x3f9) {
      DAT_100e0688 = param_1;
      return 1;
    }
  }
  else if (DAT_100e069c == 2) {
    uVar3 = param_1 + 0xf & 0xfffffff0;
    if (uVar3 < 0x781) {
      DAT_10020904 = uVar3;
      return 1;
    }
  }
  else if ((DAT_100e069c == 1) && (param_1 != 0)) {
    FUN_10008478(&param_1);
    if ((byte)param_1 < 6) {
      uVar3 = uVar3 + 0xf & 0xfffffff0;
      if ((uVar3 < 0x781) && (ppuVar2 = FUN_1000972d(), ppuVar2 != (undefined **)0x0)) {
        DAT_10020904 = uVar3;
        DAT_100e069c = 2;
        return 1;
      }
    }
    else if ((uVar3 < 0x3f9) && (iVar1 = FUN_100087c4(uVar3), iVar1 != 0)) {
      DAT_100e0688 = uVar3;
      DAT_100e069c = 3;
      return 1;
    }
  }
  return 0;
}

