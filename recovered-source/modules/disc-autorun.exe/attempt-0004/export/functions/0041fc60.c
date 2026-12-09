/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041fc60 FUN_0041fc60
 * Signature and identifiers may be inferred. Body: 0041fc60-0041fdd9;0041fdf6-0041fe10
 * Decompiler message: 
 */

void FUN_0041fc60(int param_1)

{
  BOOL BVar1;
  DWORD DVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  char *pcVar7;
  char *pcVar8;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar9;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 uVar10;
  int iVar11;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar12;
  HGLOBAL pvVar13;
  uint *puVar14;
  undefined4 uVar15;
  undefined1 *puVar16;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  int local_78;
  uint *local_74;
  undefined4 *local_70;
  CHAR local_6c [80];
  LPBYTE local_1c;
  char *local_18;
  CHAR *local_14;
  DWORD local_10;
  DWORD local_c;
  int local_8;
  
  puStack_88 = &stack0xfffffffc;
  local_78 = 0;
  local_74 = (uint *)0x0;
  local_70 = (undefined4 *)0x0;
  puStack_8c = &LAB_0041fe11;
  puStack_90 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_90;
  local_c = 0;
  local_10 = 0;
  local_8 = param_1;
  BVar1 = EnumPrintersA(1,(LPSTR)0x0,5,(LPBYTE)0x0,0,&local_c,&local_10);
  if (BVar1 == 0) {
    DVar2 = GetLastError();
    if (DVar2 != 0x7a) {
      DVar2 = GetLastError();
      if (DVar2 == 0x7b) {
        FUN_0040545c((undefined4 *)PTR_PTR_0047cac4,(int *)&local_70);
        FUN_0041f080(local_70);
      }
      else {
        FUN_0040c120();
      }
    }
  }
  local_1c = (LPBYTE)FUN_00407e20(local_c);
  puVar16 = &LAB_0041fdda;
  uVar15 = *in_FS_OFFSET;
  *in_FS_OFFSET = &stack0xffffff64;
  EnumPrintersA(1,(LPSTR)0x0,5,local_1c,local_c,&local_c,&local_10);
  if (local_10 == 0) {
    GetProfileStringA("windows","device","",local_6c,0x4f);
    local_14 = local_6c;
    local_18 = FUN_0041f04c((int *)&local_14);
    uVar9 = extraout_ECX_00;
    uVar10 = extraout_EDX_00;
  }
  else {
    local_18 = *(char **)local_1c;
    uVar9 = extraout_ECX;
    uVar10 = extraout_EDX;
  }
  piVar3 = (int *)FUN_0041fa20(local_8,uVar10,uVar9);
  iVar4 = (**(code **)(*piVar3 + 0x14))();
  if (-1 < iVar4 + -1) {
    iVar11 = 0;
    uVar12 = true;
    do {
      iVar5 = (**(code **)(*piVar3 + 0x18))(piVar3,iVar11);
      puVar14 = *(uint **)(iVar5 + 8);
      FUN_00403ca0((int *)&local_74,local_18);
      FUN_00403e78(puVar14,local_74);
      if ((bool)uVar12) {
        iVar4 = (**(code **)(*piVar3 + 0x18))(piVar3,iVar11);
        pcVar6 = FUN_00403f2c(*(undefined **)(iVar4 + 0xc));
        pvVar13 = (HGLOBAL)0x0;
        pcVar7 = FUN_00403f2c(*(undefined **)(iVar4 + 4));
        pcVar8 = FUN_00403f2c(*(undefined **)(iVar4 + 8));
        FUN_0041f754(local_8,pcVar8,pcVar7,pvVar13,pcVar6);
        FUN_0040363c();
        *in_FS_OFFSET = puVar16;
        puStack_90 = &LAB_0041fe18;
        FUN_00403b0c(&local_78,3);
        return;
      }
      iVar11 = iVar11 + 1;
      iVar4 = iVar4 + -1;
      uVar12 = iVar4 == 0;
    } while (!(bool)uVar12);
  }
  *in_FS_OFFSET = uVar15;
  FUN_0040271c((int)local_1c);
  return;
}

