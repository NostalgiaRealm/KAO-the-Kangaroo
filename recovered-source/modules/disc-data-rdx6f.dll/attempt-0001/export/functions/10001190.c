/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10001190 thunk_FUN_10006210
 * Signature and identifiers may be inferred. Body: 10001190-10001194
 * Decompiler message: 
 */

void thunk_FUN_10006210(void)

{
  int iVar1;
  uint unaff_EBX;
  int iVar2;
  uint unaff_EBP;
  uint unaff_ESI;
  int *piVar3;
  uint unaff_EDI;
  uint uVar4;
  int *piStack_30;
  undefined4 *puStack_2c;
  undefined4 *puStack_28;
  undefined4 *puStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  int iStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  puStack_24 = &uStack_1c;
  iStack_c = 0;
  puStack_28 = &uStack_14;
  uStack_8 = 0;
  uStack_4 = 0;
  puStack_2c = &uStack_10;
  uStack_10 = 0x1000;
  piStack_30 = DAT_100bed34;
  iVar1 = (**(code **)(*DAT_100bed34 + 0x5c))();
  if (iVar1 < 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_GetAvailableVidMem_failed_1001e60c);
  }
  iVar1 = iStack_c;
  uVar4 = 0;
  iVar2 = 0;
  piVar3 = &DAT_10031f60;
  do {
    if ((piVar3[-0x87] != 0) && ((*piVar3 == 0 || (iVar1 != 0)))) {
      if (piVar3[-2] != 0) {
        if (piVar3[-1] == 0) {
          uVar4 = uVar4 + piVar3[-0x86] * piVar3[-0x85] * 4;
        }
        else {
          uVar4 = uVar4 + 0x400 + piVar3[-0x86] * piVar3[-0x85];
        }
      }
      thunk_FUN_10006130(iVar2);
    }
    piVar3 = piVar3 + 0x8d;
    iVar2 = iVar2 + 1;
  } while (piVar3 < &DAT_100bef60);
  uStack_1c = 0;
  uStack_18 = 0;
  uStack_14 = 0;
  uStack_20 = 0x1000;
  iVar1 = (**(code **)(*DAT_100bed34 + 0x5c))(DAT_100bed34,&uStack_20,&puStack_28,&piStack_30);
  if (iVar1 < 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_GetAvailableVidMem_failed_1001e60c);
  }
  (**(code **)(DAT_100de130 + 8))
            (s_rdx6___dk__dk__>__dk__dk___dk_us_1001e5c8,unaff_ESI >> 10,unaff_EBX >> 10,
             unaff_EDI >> 10,unaff_EBP >> 10,unaff_EDI - unaff_ESI >> 10,uVar4 >> 10);
  (**(code **)(*DAT_100bed38 + 0x2c))(DAT_100bed38);
  return;
}

