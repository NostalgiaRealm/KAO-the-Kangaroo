/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046fb20 FUN_0046fb20
 * Signature and identifiers may be inferred. Body: 0046fb20-0046ff1a
 * Decompiler message: 
 */

void FUN_0046fb20(int param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  int *piVar5;
  HDC pHVar6;
  int mode;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 uVar7;
  undefined4 extraout_ECX_05;
  undefined4 extraout_ECX_06;
  undefined4 extraout_ECX_07;
  undefined4 extraout_ECX_08;
  undefined4 extraout_ECX_09;
  undefined4 extraout_ECX_10;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  undefined4 uVar8;
  undefined4 extraout_EDX_05;
  undefined4 extraout_EDX_06;
  undefined4 extraout_EDX_07;
  undefined4 extraout_EDX_08;
  undefined4 extraout_EDX_09;
  undefined4 extraout_EDX_10;
  int iVar9;
  bool bVar10;
  undefined *puVar11;
  int iVar12;
  int local_30 [4];
  int local_20 [4];
  
  piVar5 = *(int **)(param_1 + 0x144);
  piVar1 = (int *)FUN_0044cac0(param_1,param_2,param_3);
  FUN_00417970(piVar1,0,0,piVar5);
  iVar2 = FUN_00404cb8(*(int *)(param_1 + 0x168));
  if (-1 < iVar2 + -1) {
    iVar9 = 0;
    do {
      if (((*(char *)(*(int *)(param_1 + 0x168) + 0x14 + iVar9 * 0x24) != '\0') &&
          (*(char *)(*(int *)(param_1 + 0x168) + 0x15 + iVar9 * 0x24) != '\0')) ||
         (*(char *)(*(int *)(param_1 + 0x168) + 0x20 + iVar9 * 0x24) != '\0')) {
        FUN_0040ede8(*(undefined4 *)(*(int *)(param_1 + 0x168) + 4 + iVar9 * 0x24),
                     *(undefined4 *)(*(int *)(param_1 + 0x168) + 8 + iVar9 * 0x24),
                     *(int *)(*(int *)(param_1 + 0x168) + 4 + iVar9 * 0x24) +
                     *(int *)(*(int *)(param_1 + 0x168) + 0xc + iVar9 * 0x24),local_30,
                     *(int *)(*(int *)(param_1 + 0x168) + 8 + iVar9 * 0x24) +
                     *(int *)(*(int *)(param_1 + 0x168) + 0x10 + iVar9 * 0x24));
        piVar5 = local_30;
        FUN_0040ede8(*(undefined4 *)(*(int *)(param_1 + 0x168) + 4 + iVar9 * 0x24),
                     *(undefined4 *)(*(int *)(param_1 + 0x168) + 8 + iVar9 * 0x24),
                     *(int *)(*(int *)(param_1 + 0x168) + 4 + iVar9 * 0x24) +
                     *(int *)(*(int *)(param_1 + 0x168) + 0xc + iVar9 * 0x24),local_20,
                     *(int *)(*(int *)(param_1 + 0x168) + 8 + iVar9 * 0x24) +
                     *(int *)(*(int *)(param_1 + 0x168) + 0x10 + iVar9 * 0x24));
        piVar1 = local_20;
        piVar3 = (int *)FUN_0041c4a0(*(int **)(param_1 + 0x14c));
        piVar4 = (int *)FUN_0044cac0(param_1,extraout_EDX,extraout_ECX);
        FUN_004178e8(piVar4,piVar1,piVar3,piVar5);
      }
      iVar9 = iVar9 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  iVar2 = FUN_00404cb8(*(int *)(param_1 + 0x170));
  if (-1 < iVar2 + -1) {
    iVar9 = 0;
    uVar7 = extraout_ECX_00;
    uVar8 = extraout_EDX_00;
    do {
      if (*(char *)(*(int *)(param_1 + 0x170) + 0x18 + iVar9 * 0x30) == '\x01') {
        if (iVar9 == *(int *)(param_1 + 0x1b4)) {
          piVar5 = *(int **)(*(int *)(param_1 + 0x170) + 8 + iVar9 * 0x30);
          piVar1 = (int *)FUN_0044cac0(param_1,uVar8,uVar7);
          FUN_00417970(piVar1,*(int *)(*(int *)(param_1 + 0x170) + 0xc + iVar9 * 0x30) +
                              *(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar9 * 0x30),
                       *(int *)(*(int *)(param_1 + 0x170) + 0x10 + iVar9 * 0x30),piVar5);
          uVar7 = extraout_ECX_01;
          uVar8 = extraout_EDX_01;
        }
        else {
          piVar5 = *(int **)(*(int *)(param_1 + 0x170) + 4 + iVar9 * 0x30);
          piVar1 = (int *)FUN_0044cac0(param_1,uVar8,uVar7);
          FUN_00417970(piVar1,*(int *)(*(int *)(param_1 + 0x170) + 0xc + iVar9 * 0x30) +
                              *(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar9 * 0x30),
                       *(int *)(*(int *)(param_1 + 0x170) + 0x10 + iVar9 * 0x30),piVar5);
          uVar7 = extraout_ECX_02;
          uVar8 = extraout_EDX_02;
        }
      }
      else if (iVar9 == *(int *)(param_1 + 0x1b4)) {
        piVar5 = *(int **)(*(int *)(param_1 + 0x170) + 8 + iVar9 * 0x30);
        piVar1 = (int *)FUN_0044cac0(param_1,uVar8,uVar7);
        FUN_00417970(piVar1,*(int *)(*(int *)(param_1 + 0x170) + 0xc + iVar9 * 0x30),
                     *(int *)(*(int *)(param_1 + 0x170) + 0x10 + iVar9 * 0x30) +
                     *(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar9 * 0x30),piVar5);
        uVar7 = extraout_ECX_03;
        uVar8 = extraout_EDX_03;
      }
      else {
        piVar5 = *(int **)(*(int *)(param_1 + 0x170) + 4 + iVar9 * 0x30);
        piVar1 = (int *)FUN_0044cac0(param_1,uVar8,uVar7);
        FUN_00417970(piVar1,*(int *)(*(int *)(param_1 + 0x170) + 0xc + iVar9 * 0x30),
                     *(int *)(*(int *)(param_1 + 0x170) + 0x10 + iVar9 * 0x30) +
                     *(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar9 * 0x30),piVar5);
        uVar7 = extraout_ECX_04;
        uVar8 = extraout_EDX_04;
      }
      iVar9 = iVar9 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  iVar2 = FUN_00404cb8(*(int *)(param_1 + 0x16c));
  if (-1 < iVar2 + -1) {
    iVar9 = 0;
    bVar10 = true;
    do {
      FUN_00403e78(*(uint **)(*(int *)(param_1 + 0x16c) + 0x10 + iVar9 * 0x24),(uint *)"Number");
      if (bVar10) {
        FUN_0047057c(param_1,*(int *)(*(int *)(param_1 + 0x16c) + 4 + iVar9 * 0x24),
                     *(int *)(*(int *)(param_1 + 0x16c) + 8 + iVar9 * 0x24),
                     *(int *)(*(int *)(param_1 + 0x16c) + 0x14 + iVar9 * 0x24));
      }
      else {
        FUN_00403e78(*(uint **)(*(int *)(param_1 + 0x16c) + 0x10 + iVar9 * 0x24),
                     (uint *)&LAB_0046ff34);
        if (bVar10) {
          FUN_004706ac(param_1,*(int *)(*(int *)(param_1 + 0x16c) + 4 + iVar9 * 0x24),
                       *(int *)(*(int *)(param_1 + 0x16c) + 8 + iVar9 * 0x24),
                       *(int *)(*(int *)(param_1 + 0x16c) + 0x14 + iVar9 * 0x24));
        }
        else {
          piVar5 = (int *)FUN_0044cac0(param_1,extraout_EDX_05,extraout_ECX_05);
          pHVar6 = (HDC)FUN_00417f24(piVar5);
          mode = GetBkMode(pHVar6);
          iVar12 = 1;
          piVar5 = (int *)FUN_0044cac0(param_1,extraout_EDX_06,extraout_ECX_06);
          pHVar6 = (HDC)FUN_00417f24(piVar5);
          SetBkMode(pHVar6,iVar12);
          iVar12 = FUN_0044cac0(param_1,extraout_EDX_07,extraout_ECX_07);
          (**(code **)(**(int **)(iVar12 + 0xc) + 8))
                    (*(int **)(iVar12 + 0xc),
                     *(undefined4 *)(*(int *)(param_1 + 0x16c) + 0xc + iVar9 * 0x24));
          iVar12 = FUN_0044cac0(param_1,extraout_EDX_08,extraout_ECX_08);
          *(undefined4 *)(iVar12 + 0x54) = 2;
          iVar12 = *(int *)(*(int *)(param_1 + 0x16c) + 8 + iVar9 * 0x24);
          puVar11 = *(undefined **)(*(int *)(param_1 + 0x16c) + 0x14 + iVar9 * 0x24);
          FUN_0040ede8(*(undefined4 *)(*(int *)(param_1 + 0x16c) + 4 + iVar9 * 0x24),
                       *(undefined4 *)(*(int *)(param_1 + 0x16c) + 8 + iVar9 * 0x24),
                       *(int *)(*(int *)(param_1 + 0x16c) + 4 + iVar9 * 0x24) +
                       *(int *)(*(int *)(param_1 + 0x16c) + 0x1c + iVar9 * 0x24),local_30,
                       *(int *)(*(int *)(param_1 + 0x16c) + 8 + iVar9 * 0x24) +
                       *(int *)(*(int *)(param_1 + 0x16c) + 0x20 + iVar9 * 0x24));
          piVar5 = local_30;
          piVar1 = (int *)FUN_0044cac0(param_1,extraout_EDX_09,extraout_ECX_09);
          FUN_00417c9c(piVar1,piVar5,*(int *)(*(int *)(param_1 + 0x16c) + 4 + iVar9 * 0x24),puVar11,
                       iVar12);
          piVar5 = (int *)FUN_0044cac0(param_1,extraout_EDX_10,extraout_ECX_10);
          pHVar6 = (HDC)FUN_00417f24(piVar5);
          SetBkMode(pHVar6,mode);
        }
      }
      iVar9 = iVar9 + 1;
      iVar2 = iVar2 + -1;
      bVar10 = iVar2 == 0;
    } while (!bVar10);
  }
  *(undefined1 *)(param_1 + 0x179) = 0;
  return;
}

