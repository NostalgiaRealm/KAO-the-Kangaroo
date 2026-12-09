/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046f95c reviewed_launcher_0046f95c
 * Signature and identifiers may be inferred. Body: 0046f95c-0046fb1e
 * Decompiler message: 
 */

void reviewed_launcher_0046f95c
               (int param_1,undefined1 param_2,undefined1 param_3,undefined4 param_4,
               undefined4 param_5)

{
  POINT pt;
  POINT pt_00;
  int iVar1;
  BOOL BVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 uVar3;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 uVar4;
  int iVar5;
  LONG LVar6;
  LONG LVar7;
  RECT RStack_24;
  LONG LStack_14;
  LONG LStack_10;
  int iStack_c;
  undefined1 uStack_6;
  undefined1 uStack_5;
  
  uStack_6 = param_3;
  uStack_5 = param_2;
  FUN_00403ae8((int *)(param_1 + 0x174));
  *(undefined1 *)(param_1 + 0x1b0) = 0;
  *(undefined1 *)(param_1 + 0x1b1) = 0;
  *(undefined4 *)(param_1 + 0x1b4) = 0xffffffff;
  iVar1 = FUN_00404cb8(*(int *)(param_1 + 0x168));
  if (-1 < iVar1 + -1) {
    iVar5 = 0;
    iStack_c = iVar1;
    do {
      FUN_0040edd0(param_5,param_4,&LStack_14);
      LVar6 = LStack_14;
      LVar7 = LStack_10;
      FUN_0040ede8(*(undefined4 *)(*(int *)(param_1 + 0x168) + 4 + iVar5 * 0x24),
                   *(undefined4 *)(*(int *)(param_1 + 0x168) + 8 + iVar5 * 0x24),
                   *(int *)(*(int *)(param_1 + 0x168) + 4 + iVar5 * 0x24) +
                   *(int *)(*(int *)(param_1 + 0x168) + 0xc + iVar5 * 0x24),&RStack_24.left,
                   *(int *)(*(int *)(param_1 + 0x168) + 8 + iVar5 * 0x24) +
                   *(int *)(*(int *)(param_1 + 0x168) + 0x10 + iVar5 * 0x24));
      pt.y = LVar7;
      pt.x = LVar6;
      BVar2 = PtInRect(&RStack_24,pt);
      if (BVar2 != 0) {
        FUN_00403b3c((int *)(param_1 + 0x174),
                     *(undefined4 **)(*(int *)(param_1 + 0x168) + iVar5 * 0x24));
        *(undefined1 *)(*(int *)(param_1 + 0x168) + 0x20 + iVar5 * 0x24) = 0;
        break;
      }
      iVar5 = iVar5 + 1;
      iStack_c = iStack_c + -1;
    } while (iStack_c != 0);
  }
  iVar1 = FUN_00404cb8(*(int *)(param_1 + 0x16c));
  uVar3 = extraout_ECX;
  uVar4 = extraout_EDX;
  if (-1 < iVar1 + -1) {
    iVar5 = 0;
    iStack_c = iVar1;
    do {
      FUN_0040edd0(param_5,param_4,&LStack_14);
      LVar6 = LStack_14;
      LVar7 = LStack_10;
      FUN_0040ede8(*(undefined4 *)(*(int *)(param_1 + 0x16c) + 4 + iVar5 * 0x24),
                   *(undefined4 *)(*(int *)(param_1 + 0x16c) + 8 + iVar5 * 0x24),
                   *(int *)(*(int *)(param_1 + 0x16c) + 4 + iVar5 * 0x24) +
                   *(int *)(*(int *)(param_1 + 0x16c) + 0x1c + iVar5 * 0x24),&RStack_24.left,
                   *(int *)(*(int *)(param_1 + 0x16c) + 8 + iVar5 * 0x24) +
                   *(int *)(*(int *)(param_1 + 0x16c) + 0x20 + iVar5 * 0x24));
      pt_00.y = LVar7;
      pt_00.x = LVar6;
      BVar2 = PtInRect(&RStack_24,pt_00);
      if (BVar2 != 0) {
        FUN_00403b3c((int *)(param_1 + 0x174),
                     *(undefined4 **)(*(int *)(param_1 + 0x16c) + iVar5 * 0x24));
        uVar3 = extraout_ECX_01;
        uVar4 = extraout_EDX_01;
        break;
      }
      iVar5 = iVar5 + 1;
      iStack_c = iStack_c + -1;
      uVar3 = extraout_ECX_00;
      uVar4 = extraout_EDX_00;
    } while (iStack_c != 0);
  }
  FUN_0046fb20(param_1,uVar4,uVar3);
  func_0x0046ffac(param_1,*(undefined4 *)(param_1 + 0x174),uStack_5,param_4,param_5,uStack_6);
  return;
}

