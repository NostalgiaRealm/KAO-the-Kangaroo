/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046f184 reviewed_launcher_0046f184
 * Signature and identifiers may be inferred. Body: 0046f184-0046f958
 * Decompiler message: 
 */

void reviewed_launcher_0046f184(int param_1,undefined4 param_2,int param_3,int param_4)

{
  POINT pt;
  POINT pt_00;
  POINT pt_01;
  POINT pt_02;
  int iVar1;
  BOOL BVar2;
  int *piVar3;
  int *piVar4;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  int iVar5;
  LONG LVar6;
  int *piVar7;
  LONG LVar8;
  RECT *pRVar9;
  int aiStack_38 [4];
  RECT RStack_28;
  LONG LStack_18;
  LONG LStack_14;
  int iStack_10;
  int iStack_c;
  undefined1 uStack_5;
  
  uStack_5 = (undefined1)param_2;
  iStack_c = param_3;
  if (*(char *)(param_1 + 0x179) != '\0') {
    FUN_0046fb20(param_1,param_2,param_3);
  }
  FUN_00403ae8((int *)(param_1 + 0x70));
  *(undefined1 *)(param_1 + 0x17a) = *(undefined1 *)(param_1 + 0x17b);
  FUN_00403ae8((int *)(param_1 + 0x174));
  if (*(char *)(param_1 + 0x1b1) == '\x01') {
    iVar1 = FUN_00404cb8(*(int *)(param_1 + 0x170));
    if (-1 < iVar1 + -1) {
      iVar5 = 0;
      iStack_10 = iVar1;
      do {
        if (*(char *)(*(int *)(param_1 + 0x170) + 0x18 + iVar5 * 0x30) == '\x01') {
          if (((*(int *)(*(int *)(param_1 + 0x170) + 0xc + iVar5 * 0x30) <= iStack_c) &&
              (iStack_c <=
               *(int *)(*(int *)(param_1 + 0x170) + 0xc + iVar5 * 0x30) +
               *(int *)(*(int *)(param_1 + 0x170) + 0x14 + iVar5 * 0x30))) &&
             (iVar5 == *(int *)(param_1 + 0x1b4))) {
            FUN_00403b3c((int *)(param_1 + 0x174),
                         *(undefined4 **)(*(int *)(param_1 + 0x170) + iVar5 * 0x30));
            *(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar5 * 0x30) =
                 (iStack_c - *(int *)(*(int *)(param_1 + 0x170) + 0xc + iVar5 * 0x30)) -
                 *(int *)(param_1 + 0x1b8);
            if (*(int *)(*(int *)(param_1 + 0x170) + 0x14 + iVar5 * 0x30) -
                *(int *)(*(int *)(param_1 + 0x170) + 0x20 + iVar5 * 0x30) <
                *(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar5 * 0x30)) {
              *(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar5 * 0x30) =
                   *(int *)(*(int *)(param_1 + 0x170) + 0x14 + iVar5 * 0x30) -
                   *(int *)(*(int *)(param_1 + 0x170) + 0x20 + iVar5 * 0x30);
            }
            if (*(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar5 * 0x30) < 0) {
              *(undefined4 *)(*(int *)(param_1 + 0x170) + 0x1c + iVar5 * 0x30) = 0;
            }
            *(char *)(*(int *)(param_1 + 0x170) + 0x19 + iVar5 * 0x30) =
                 (char)((*(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar5 * 0x30) * 100) /
                       (*(int *)(*(int *)(param_1 + 0x170) + 0x14 + iVar5 * 0x30) -
                       *(int *)(*(int *)(param_1 + 0x170) + 0x20 + iVar5 * 0x30)));
            func_0x00470928(param_1,*(int *)(param_1 + 0x170) + iVar5 * 0x30);
            func_0x0047008c(param_1,*(undefined4 *)(param_1 + 0x174),
                            *(undefined1 *)(*(int *)(param_1 + 0x170) + 0x19 + iVar5 * 0x30));
            FUN_0046fb20(param_1,extraout_EDX,extraout_ECX);
          }
        }
        else if (((*(int *)(*(int *)(param_1 + 0x170) + 0x10 + iVar5 * 0x30) <= param_4) &&
                 (param_4 <=
                  *(int *)(*(int *)(param_1 + 0x170) + 0x10 + iVar5 * 0x30) +
                  *(int *)(*(int *)(param_1 + 0x170) + 0x14 + iVar5 * 0x30))) &&
                (iVar5 == *(int *)(param_1 + 0x1b4))) {
          FUN_00403b3c((int *)(param_1 + 0x174),
                       *(undefined4 **)(*(int *)(param_1 + 0x170) + iVar5 * 0x30));
          *(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar5 * 0x30) =
               param_4 - *(int *)(*(int *)(param_1 + 0x170) + 0x10 + iVar5 * 0x30);
          if (*(int *)(*(int *)(param_1 + 0x170) + 0x14 + iVar5 * 0x30) -
              *(int *)(*(int *)(param_1 + 0x170) + 0x24 + iVar5 * 0x30) <
              *(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar5 * 0x30)) {
            *(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar5 * 0x30) =
                 *(int *)(*(int *)(param_1 + 0x170) + 0x14 + iVar5 * 0x30) -
                 *(int *)(*(int *)(param_1 + 0x170) + 0x24 + iVar5 * 0x30);
          }
          *(char *)(*(int *)(param_1 + 0x170) + 0x19 + iVar5 * 0x30) =
               (char)((*(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar5 * 0x30) * 100) /
                     (*(int *)(*(int *)(param_1 + 0x170) + 0x14 + iVar5 * 0x30) -
                     *(int *)(*(int *)(param_1 + 0x170) + 0x24 + iVar5 * 0x30)));
          func_0x00470928(param_1,*(int *)(param_1 + 0x170) + iVar5 * 0x30);
          func_0x0047008c(param_1,*(undefined4 *)(param_1 + 0x174),
                          *(undefined1 *)(*(int *)(param_1 + 0x170) + 0x19 + iVar5 * 0x30));
          FUN_0046fb20(param_1,extraout_EDX_00,extraout_ECX_00);
        }
        iVar5 = iVar5 + 1;
        iStack_10 = iStack_10 + -1;
      } while (iStack_10 != 0);
      iStack_10 = 0;
    }
  }
  else {
    iVar1 = FUN_00404cb8(*(int *)(param_1 + 0x170));
    if (-1 < iVar1 + -1) {
      iVar5 = 0;
      iStack_10 = iVar1;
      do {
        if (*(char *)(*(int *)(param_1 + 0x170) + 0x18 + iVar5 * 0x30) == '\x01') {
          FUN_0040edd0(iStack_c,param_4,&LStack_18);
          LVar6 = LStack_18;
          LVar8 = LStack_14;
          FUN_0040ede8(*(undefined4 *)(*(int *)(param_1 + 0x170) + 0xc + iVar5 * 0x30),
                       *(undefined4 *)(*(int *)(param_1 + 0x170) + 0x10 + iVar5 * 0x30),
                       *(int *)(*(int *)(param_1 + 0x170) + 0xc + iVar5 * 0x30) +
                       *(int *)(*(int *)(param_1 + 0x170) + 0x14 + iVar5 * 0x30),&RStack_28.left,
                       *(int *)(*(int *)(param_1 + 0x170) + 0x10 + iVar5 * 0x30) +
                       *(int *)(*(int *)(param_1 + 0x170) + 0x24 + iVar5 * 0x30));
          pt.y = LVar8;
          pt.x = LVar6;
          BVar2 = PtInRect(&RStack_28,pt);
          if (BVar2 != 0) {
            FUN_00403b3c((int *)(param_1 + 0x70),
                         *(undefined4 **)(*(int *)(param_1 + 0x170) + 0x28 + iVar5 * 0x30));
          }
        }
        else {
          FUN_0040edd0(iStack_c,param_4,&LStack_18);
          LVar6 = LStack_18;
          LVar8 = LStack_14;
          FUN_0040ede8(*(undefined4 *)(*(int *)(param_1 + 0x170) + 0xc + iVar5 * 0x30),
                       *(undefined4 *)(*(int *)(param_1 + 0x170) + 0x10 + iVar5 * 0x30),
                       *(int *)(*(int *)(param_1 + 0x170) + 0xc + iVar5 * 0x30) +
                       *(int *)(*(int *)(param_1 + 0x170) + 0x20 + iVar5 * 0x30),&RStack_28.left,
                       *(int *)(*(int *)(param_1 + 0x170) + 0x10 + iVar5 * 0x30) +
                       *(int *)(*(int *)(param_1 + 0x170) + 0x14 + iVar5 * 0x30));
          pt_00.y = LVar8;
          pt_00.x = LVar6;
          BVar2 = PtInRect(&RStack_28,pt_00);
          if (BVar2 != 0) {
            FUN_00403b3c((int *)(param_1 + 0x70),
                         *(undefined4 **)(*(int *)(param_1 + 0x170) + 0x28 + iVar5 * 0x30));
          }
        }
        iVar5 = iVar5 + 1;
        iStack_10 = iStack_10 + -1;
      } while (iStack_10 != 0);
    }
  }
  iVar1 = FUN_00404cb8(*(int *)(param_1 + 0x168));
  if (-1 < iVar1 + -1) {
    iVar5 = 0;
    iStack_10 = iVar1;
    do {
      FUN_0040edd0(iStack_c,param_4,&LStack_18);
      LVar6 = LStack_18;
      LVar8 = LStack_14;
      FUN_0040ede8(*(undefined4 *)(*(int *)(param_1 + 0x168) + 4 + iVar5 * 0x24),
                   *(undefined4 *)(*(int *)(param_1 + 0x168) + 8 + iVar5 * 0x24),
                   *(int *)(*(int *)(param_1 + 0x168) + 4 + iVar5 * 0x24) +
                   *(int *)(*(int *)(param_1 + 0x168) + 0xc + iVar5 * 0x24),&RStack_28.left,
                   *(int *)(*(int *)(param_1 + 0x168) + 8 + iVar5 * 0x24) +
                   *(int *)(*(int *)(param_1 + 0x168) + 0x10 + iVar5 * 0x24));
      pt_01.y = LVar8;
      pt_01.x = LVar6;
      BVar2 = PtInRect(&RStack_28,pt_01);
      if (BVar2 != 0) {
        *(undefined1 *)(param_1 + 0x17b) = 1;
        FUN_00403b3c((int *)(param_1 + 0x174),
                     *(undefined4 **)(*(int *)(param_1 + 0x168) + iVar5 * 0x24));
        if (*(char *)(param_1 + 0x158) == '\x01') {
          FUN_0040ede8(*(undefined4 *)(*(int *)(param_1 + 0x168) + 4 + iVar5 * 0x24),
                       *(undefined4 *)(*(int *)(param_1 + 0x168) + 8 + iVar5 * 0x24),
                       *(int *)(*(int *)(param_1 + 0x168) + 4 + iVar5 * 0x24) +
                       *(int *)(*(int *)(param_1 + 0x168) + 0xc + iVar5 * 0x24),&RStack_28.left,
                       *(int *)(*(int *)(param_1 + 0x168) + 8 + iVar5 * 0x24) +
                       *(int *)(*(int *)(param_1 + 0x168) + 0x10 + iVar5 * 0x24));
          pRVar9 = &RStack_28;
          FUN_0040ede8(*(undefined4 *)(*(int *)(param_1 + 0x168) + 4 + iVar5 * 0x24),
                       *(undefined4 *)(*(int *)(param_1 + 0x168) + 8 + iVar5 * 0x24),
                       *(int *)(*(int *)(param_1 + 0x168) + 4 + iVar5 * 0x24) +
                       *(int *)(*(int *)(param_1 + 0x168) + 0xc + iVar5 * 0x24),aiStack_38,
                       *(int *)(*(int *)(param_1 + 0x168) + 8 + iVar5 * 0x24) +
                       *(int *)(*(int *)(param_1 + 0x168) + 0x10 + iVar5 * 0x24));
          piVar7 = aiStack_38;
          piVar3 = (int *)FUN_0041c4a0(*(int **)(param_1 + 0x148));
          piVar4 = (int *)FUN_0044cac0(param_1,extraout_EDX_01,extraout_ECX_01);
          FUN_004178e8(piVar4,piVar7,piVar3,&pRVar9->left);
        }
        FUN_00403b3c((int *)(param_1 + 0x70),
                     *(undefined4 **)(*(int *)(param_1 + 0x168) + 0x1c + iVar5 * 0x24));
        break;
      }
      if (*(char *)(*(int *)(param_1 + 0x168) + 0x20 + iVar5 * 0x24) == '\x01') {
        *(undefined1 *)(*(int *)(param_1 + 0x168) + 0x20 + iVar5 * 0x24) = 0;
      }
      *(undefined1 *)(param_1 + 0x17b) = 0;
      iVar5 = iVar5 + 1;
      iStack_10 = iStack_10 + -1;
    } while (iStack_10 != 0);
  }
  iVar1 = FUN_00404cb8(*(int *)(param_1 + 0x16c));
  if (-1 < iVar1 + -1) {
    iVar5 = 0;
    iStack_10 = iVar1;
    do {
      FUN_0040edd0(iStack_c,param_4,&LStack_18);
      LVar6 = LStack_18;
      LVar8 = LStack_14;
      FUN_0040ede8(*(undefined4 *)(*(int *)(param_1 + 0x16c) + 4 + iVar5 * 0x24),
                   *(undefined4 *)(*(int *)(param_1 + 0x16c) + 8 + iVar5 * 0x24),
                   *(int *)(*(int *)(param_1 + 0x16c) + 4 + iVar5 * 0x24) +
                   *(int *)(*(int *)(param_1 + 0x16c) + 0x1c + iVar5 * 0x24),&RStack_28.left,
                   *(int *)(*(int *)(param_1 + 0x16c) + 8 + iVar5 * 0x24) +
                   *(int *)(*(int *)(param_1 + 0x16c) + 0x20 + iVar5 * 0x24));
      pt_02.y = LVar8;
      pt_02.x = LVar6;
      BVar2 = PtInRect(&RStack_28,pt_02);
      if (BVar2 != 0) {
        FUN_00403b3c((int *)(param_1 + 0x174),
                     *(undefined4 **)(*(int *)(param_1 + 0x16c) + iVar5 * 0x24));
        FUN_00403b3c((int *)(param_1 + 0x70),
                     *(undefined4 **)(*(int *)(param_1 + 0x16c) + 0x18 + iVar5 * 0x24));
        break;
      }
      iVar5 = iVar5 + 1;
      iStack_10 = iStack_10 + -1;
    } while (iStack_10 != 0);
  }
  if (*(char *)(param_1 + 0x17a) != *(char *)(param_1 + 0x17b)) {
    *(undefined1 *)(param_1 + 0x179) = 1;
  }
  func_0x0047001c(param_1,*(undefined4 *)(param_1 + 0x174),uStack_5,param_4,iStack_c);
  reviewed_launcher_0042d870(param_1,uStack_5,iStack_c,param_4);
  return;
}

