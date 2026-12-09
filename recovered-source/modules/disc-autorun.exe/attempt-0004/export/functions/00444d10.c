/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00444d10 FUN_00444d10
 * Signature and identifiers may be inferred. Body: 00444d10-00444ec3
 * Decompiler message: 
 */

void FUN_00444d10(int *param_1,int *param_2)

{
  bool bVar1;
  int iVar2;
  int *piVar3;
  HMENU pHVar4;
  HWND pHVar5;
  HMENU pHVar6;
  undefined4 uVar7;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  int iVar8;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar9;
  byte *local_14;
  int local_10;
  undefined1 local_c;
  int local_8;
  
  uVar7 = 0;
  local_14 = (byte *)0x0;
  uVar9 = *in_FS_OFFSET;
  *in_FS_OFFSET = &stack0xffffffd4;
  if ((param_2 != (int *)0x0) &&
     (iVar2 = FUN_00448208(DAT_0047d7d4), uVar7 = extraout_ECX, -1 < iVar2 + -1)) {
    iVar8 = 0;
    local_8 = iVar2;
    do {
      iVar2 = FUN_004481f4(DAT_0047d7d4,iVar8);
      uVar7 = extraout_ECX_00;
      if ((param_2 == *(int **)(iVar2 + 0x230)) &&
         (piVar3 = (int *)FUN_004481f4(DAT_0047d7d4,iVar8), uVar7 = extraout_ECX_01,
         param_1 != piVar3)) {
        local_10 = param_2[2];
        local_c = 0xb;
        piVar3 = &local_10;
        uVar9 = 0;
        FUN_0040545c((undefined4 *)PTR_PTR_0047cad0,(int *)&local_14);
        uVar7 = FUN_0040b0b0((int)&DAT_0040e188,'\x01',local_14,uVar9,piVar3);
        FUN_0040359c(uVar7);
        uVar7 = extraout_ECX_02;
      }
      iVar8 = iVar8 + 1;
      local_8 = local_8 + -1;
    } while (local_8 != 0);
  }
  if ((int *)param_1[0x8c] != (int *)0x0) {
    FUN_0043e294((int *)param_1[0x8c],0);
    uVar7 = extraout_ECX_03;
  }
  param_1[0x8c] = (int)param_2;
  if ((param_2 == (int *)0x0) ||
     ((FUN_004143b4((int)param_2,(int)param_1,uVar7), (*(byte *)(param_1 + 8) & 0x10) == 0 &&
      (*(char *)((int)param_1 + 0x211) == '\x03')))) {
    bVar1 = FUN_00432690((int)param_1);
    if (bVar1) {
      pHVar4 = (HMENU)0x0;
      pHVar5 = (HWND)FUN_00432394(param_1);
      SetMenu(pHVar5,pHVar4);
    }
  }
  else if (((*(char *)(param_1[0x8c] + 0x4c) == '\0') && (*(char *)((int)param_1 + 0x217) != '\x01')
           ) || ((*(byte *)(param_1 + 8) & 0x10) != 0)) {
    bVar1 = FUN_00432690((int)param_1);
    if (bVar1) {
      pHVar4 = (HMENU)(**(code **)(*(int *)param_1[0x8c] + 0x34))();
      pHVar5 = (HWND)FUN_00432394(param_1);
      pHVar6 = GetMenu(pHVar5);
      if (pHVar4 != pHVar6) {
        pHVar4 = (HMENU)(**(code **)(*(int *)param_1[0x8c] + 0x34))();
        pHVar5 = (HWND)FUN_00432394(param_1);
        SetMenu(pHVar5,pHVar4);
      }
      iVar2 = FUN_00432394(param_1);
      FUN_0043e294(param_2,iVar2);
    }
  }
  else if ((*(char *)((int)param_1 + 0x217) != '\x01') &&
          (bVar1 = FUN_00432690((int)param_1), bVar1)) {
    pHVar4 = (HMENU)0x0;
    pHVar5 = (HWND)FUN_00432394(param_1);
    SetMenu(pHVar5,pHVar4);
  }
  if (*(char *)((int)param_1 + 0x216) != '\0') {
    FUN_00445d78((int)param_1,'\x01');
  }
  FUN_00444c48(param_1);
  *in_FS_OFFSET = uVar9;
  FUN_00403ae8((int *)&local_14);
  return;
}

