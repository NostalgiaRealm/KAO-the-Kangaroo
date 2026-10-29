/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046e680 reviewed_launcher_0046e680
 * Signature and identifiers may be inferred. Body: 0046e680-0046f181
 * Decompiler message: 
 */

void reviewed_launcher_0046e680(int param_1,char param_2,undefined1 param_3,int param_4,int param_5)

{
  uint uVar1;
  POINT pt;
  POINT pt_00;
  POINT pt_01;
  POINT pt_02;
  POINT pt_03;
  POINT pt_04;
  int iVar2;
  BOOL BVar3;
  int *piVar4;
  int *piVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  int iVar6;
  LONG LVar7;
  int *piVar8;
  LONG LVar9;
  RECT *pRVar10;
  int aiStack_34 [4];
  RECT RStack_24;
  LONG LStack_14;
  LONG LStack_10;
  int iStack_c;
  undefined1 uStack_6;
  char cStack_5;
  
  uStack_6 = param_3;
  cStack_5 = param_2;
  FUN_00403ae8((int *)(param_1 + 0x174));
  *(undefined1 *)(param_1 + 0x1b0) = 0;
  *(undefined1 *)(param_1 + 0x1b1) = 0;
  *(undefined4 *)(param_1 + 0x1b4) = 0xffffffff;
  if (cStack_5 == '\0') {
    iVar2 = FUN_00404cb8(*(int *)(param_1 + 0x168));
    if (-1 < iVar2 + -1) {
      iVar6 = 0;
      iStack_c = iVar2;
      do {
        FUN_0040edd0(param_5,param_4,&LStack_14);
        LVar7 = LStack_14;
        LVar9 = LStack_10;
        FUN_0040ede8(*(undefined4 *)(*(int *)(param_1 + 0x168) + 4 + iVar6 * 0x24),
                     *(undefined4 *)(*(int *)(param_1 + 0x168) + 8 + iVar6 * 0x24),
                     *(int *)(*(int *)(param_1 + 0x168) + 4 + iVar6 * 0x24) +
                     *(int *)(*(int *)(param_1 + 0x168) + 0xc + iVar6 * 0x24),&RStack_24.left,
                     *(int *)(*(int *)(param_1 + 0x168) + 8 + iVar6 * 0x24) +
                     *(int *)(*(int *)(param_1 + 0x168) + 0x10 + iVar6 * 0x24));
        pt.y = LVar9;
        pt.x = LVar7;
        BVar3 = PtInRect(&RStack_24,pt);
        if (BVar3 != 0) {
          FUN_0040ede8(*(undefined4 *)(*(int *)(param_1 + 0x168) + 4 + iVar6 * 0x24),
                       *(undefined4 *)(*(int *)(param_1 + 0x168) + 8 + iVar6 * 0x24),
                       *(int *)(*(int *)(param_1 + 0x168) + 4 + iVar6 * 0x24) +
                       *(int *)(*(int *)(param_1 + 0x168) + 0xc + iVar6 * 0x24),&RStack_24.left,
                       *(int *)(*(int *)(param_1 + 0x168) + 8 + iVar6 * 0x24) +
                       *(int *)(*(int *)(param_1 + 0x168) + 0x10 + iVar6 * 0x24));
          pRVar10 = &RStack_24;
          FUN_0040ede8(*(undefined4 *)(*(int *)(param_1 + 0x168) + 4 + iVar6 * 0x24),
                       *(undefined4 *)(*(int *)(param_1 + 0x168) + 8 + iVar6 * 0x24),
                       *(int *)(*(int *)(param_1 + 0x168) + 4 + iVar6 * 0x24) +
                       *(int *)(*(int *)(param_1 + 0x168) + 0xc + iVar6 * 0x24),aiStack_34,
                       *(int *)(*(int *)(param_1 + 0x168) + 8 + iVar6 * 0x24) +
                       *(int *)(*(int *)(param_1 + 0x168) + 0x10 + iVar6 * 0x24));
          piVar8 = aiStack_34;
          piVar4 = (int *)FUN_0041c4a0(*(int **)(param_1 + 0x14c));
          piVar5 = (int *)FUN_0044cac0(param_1,extraout_EDX,extraout_ECX);
          FUN_004178e8(piVar5,piVar8,piVar4,&pRVar10->left);
          *(undefined1 *)(param_1 + 0x1b0) = 1;
          *(undefined1 *)(*(int *)(param_1 + 0x168) + 0x20 + iVar6 * 0x24) = 1;
          FUN_00403b3c((int *)(param_1 + 0x174),
                       *(undefined4 **)(*(int *)(param_1 + 0x168) + iVar6 * 0x24));
          if (*(int *)(*(int *)(param_1 + 0x168) + 0x18 + iVar6 * 0x24) != 0) {
            func_0x004700ec(param_1,iVar6);
          }
          if (*(char *)(*(int *)(param_1 + 0x168) + 0x14 + iVar6 * 0x24) != '\0') {
            *(byte *)(*(int *)(param_1 + 0x168) + 0x15 + iVar6 * 0x24) =
                 *(byte *)(*(int *)(param_1 + 0x168) + 0x15 + iVar6 * 0x24) ^ 1;
            if (*(char *)(*(int *)(param_1 + 0x168) + 0x15 + iVar6 * 0x24) == '\0') {
              FUN_0040ede8(*(undefined4 *)(*(int *)(param_1 + 0x168) + 4 + iVar6 * 0x24),
                           *(undefined4 *)(*(int *)(param_1 + 0x168) + 8 + iVar6 * 0x24),
                           *(int *)(*(int *)(param_1 + 0x168) + 4 + iVar6 * 0x24) +
                           *(int *)(*(int *)(param_1 + 0x168) + 0xc + iVar6 * 0x24),&RStack_24.left,
                           *(int *)(*(int *)(param_1 + 0x168) + 8 + iVar6 * 0x24) +
                           *(int *)(*(int *)(param_1 + 0x168) + 0x10 + iVar6 * 0x24));
              pRVar10 = &RStack_24;
              FUN_0040ede8(*(undefined4 *)(*(int *)(param_1 + 0x168) + 4 + iVar6 * 0x24),
                           *(undefined4 *)(*(int *)(param_1 + 0x168) + 8 + iVar6 * 0x24),
                           *(int *)(*(int *)(param_1 + 0x168) + 4 + iVar6 * 0x24) +
                           *(int *)(*(int *)(param_1 + 0x168) + 0xc + iVar6 * 0x24),aiStack_34,
                           *(int *)(*(int *)(param_1 + 0x168) + 8 + iVar6 * 0x24) +
                           *(int *)(*(int *)(param_1 + 0x168) + 0x10 + iVar6 * 0x24));
              piVar8 = aiStack_34;
              piVar4 = (int *)FUN_0041c4a0(*(int **)(param_1 + 0x144));
              piVar5 = (int *)FUN_0044cac0(param_1,extraout_EDX_01,extraout_ECX_01);
              FUN_004178e8(piVar5,piVar8,piVar4,&pRVar10->left);
            }
            else {
              FUN_0040ede8(*(undefined4 *)(*(int *)(param_1 + 0x168) + 4 + iVar6 * 0x24),
                           *(undefined4 *)(*(int *)(param_1 + 0x168) + 8 + iVar6 * 0x24),
                           *(int *)(*(int *)(param_1 + 0x168) + 4 + iVar6 * 0x24) +
                           *(int *)(*(int *)(param_1 + 0x168) + 0xc + iVar6 * 0x24),&RStack_24.left,
                           *(int *)(*(int *)(param_1 + 0x168) + 8 + iVar6 * 0x24) +
                           *(int *)(*(int *)(param_1 + 0x168) + 0x10 + iVar6 * 0x24));
              pRVar10 = &RStack_24;
              FUN_0040ede8(*(undefined4 *)(*(int *)(param_1 + 0x168) + 4 + iVar6 * 0x24),
                           *(undefined4 *)(*(int *)(param_1 + 0x168) + 8 + iVar6 * 0x24),
                           *(int *)(*(int *)(param_1 + 0x168) + 4 + iVar6 * 0x24) +
                           *(int *)(*(int *)(param_1 + 0x168) + 0xc + iVar6 * 0x24),aiStack_34,
                           *(int *)(*(int *)(param_1 + 0x168) + 8 + iVar6 * 0x24) +
                           *(int *)(*(int *)(param_1 + 0x168) + 0x10 + iVar6 * 0x24));
              piVar8 = aiStack_34;
              piVar4 = (int *)FUN_0041c4a0(*(int **)(param_1 + 0x14c));
              piVar5 = (int *)FUN_0044cac0(param_1,extraout_EDX_00,extraout_ECX_00);
              FUN_004178e8(piVar5,piVar8,piVar4,&pRVar10->left);
            }
          }
          break;
        }
        iVar6 = iVar6 + 1;
        iStack_c = iStack_c + -1;
      } while (iStack_c != 0);
    }
    iVar2 = FUN_00404cb8(*(int *)(param_1 + 0x16c));
    if (-1 < iVar2 + -1) {
      iVar6 = 0;
      iStack_c = iVar2;
      do {
        FUN_0040edd0(param_5,param_4,&LStack_14);
        LVar7 = LStack_14;
        LVar9 = LStack_10;
        FUN_0040ede8(*(undefined4 *)(*(int *)(param_1 + 0x16c) + 4 + iVar6 * 0x24),
                     *(undefined4 *)(*(int *)(param_1 + 0x16c) + 8 + iVar6 * 0x24),
                     *(int *)(*(int *)(param_1 + 0x16c) + 4 + iVar6 * 0x24) +
                     *(int *)(*(int *)(param_1 + 0x16c) + 0x1c + iVar6 * 0x24),&RStack_24.left,
                     *(int *)(*(int *)(param_1 + 0x16c) + 8 + iVar6 * 0x24) +
                     *(int *)(*(int *)(param_1 + 0x16c) + 0x20 + iVar6 * 0x24));
        pt_00.y = LVar9;
        pt_00.x = LVar7;
        BVar3 = PtInRect(&RStack_24,pt_00);
        if (BVar3 != 0) {
          *(undefined1 *)(param_1 + 0x1b0) = 1;
          FUN_00403b3c((int *)(param_1 + 0x174),
                       *(undefined4 **)(*(int *)(param_1 + 0x16c) + iVar6 * 0x24));
          break;
        }
        iVar6 = iVar6 + 1;
        iStack_c = iStack_c + -1;
      } while (iStack_c != 0);
    }
    iVar2 = FUN_00404cb8(*(int *)(param_1 + 0x170));
    if (-1 < iVar2 + -1) {
      iVar6 = 0;
      iStack_c = iVar2;
      do {
        if (*(char *)(*(int *)(param_1 + 0x170) + 0x18 + iVar6 * 0x30) == '\x01') {
          FUN_0040edd0(param_5,param_4,&LStack_14);
          LVar7 = LStack_14;
          LVar9 = LStack_10;
          FUN_0040ede8(*(int *)(*(int *)(param_1 + 0x170) + 0xc + iVar6 * 0x30) +
                       *(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar6 * 0x30),
                       *(undefined4 *)(*(int *)(param_1 + 0x170) + 0x10 + iVar6 * 0x30),
                       *(int *)(*(int *)(param_1 + 0x170) + 0xc + iVar6 * 0x30) +
                       *(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar6 * 0x30) +
                       *(int *)(*(int *)(param_1 + 0x170) + 0x20 + iVar6 * 0x30),&RStack_24.left,
                       *(int *)(*(int *)(param_1 + 0x170) + 0x10 + iVar6 * 0x30) +
                       *(int *)(*(int *)(param_1 + 0x170) + 0x24 + iVar6 * 0x30));
          pt_01.y = LVar9;
          pt_01.x = LVar7;
          BVar3 = PtInRect(&RStack_24,pt_01);
          if (BVar3 != 0) {
            FUN_00403b3c((int *)(param_1 + 0x174),
                         *(undefined4 **)(*(int *)(param_1 + 0x170) + iVar6 * 0x30));
            *(undefined1 *)(param_1 + 0x1b1) = 1;
            *(int *)(param_1 + 0x1b4) = iVar6;
            *(int *)(param_1 + 0x1b8) =
                 (param_5 - *(int *)(*(int *)(param_1 + 0x170) + 0xc + iVar6 * 0x30)) -
                 *(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar6 * 0x30);
            break;
          }
          FUN_0040edd0(param_5,param_4,&LStack_14);
          LVar7 = LStack_14;
          LVar9 = LStack_10;
          FUN_0040ede8(*(undefined4 *)(*(int *)(param_1 + 0x170) + 0xc + iVar6 * 0x30),
                       *(undefined4 *)(*(int *)(param_1 + 0x170) + 0x10 + iVar6 * 0x30),
                       *(int *)(*(int *)(param_1 + 0x170) + 0xc + iVar6 * 0x30) +
                       *(int *)(*(int *)(param_1 + 0x170) + 0x14 + iVar6 * 0x30),&RStack_24.left,
                       *(int *)(*(int *)(param_1 + 0x170) + 0x10 + iVar6 * 0x30) +
                       *(int *)(*(int *)(param_1 + 0x170) + 0x24 + iVar6 * 0x30));
          pt_02.y = LVar9;
          pt_02.x = LVar7;
          BVar3 = PtInRect(&RStack_24,pt_02);
          if (BVar3 != 0) {
            FUN_00403b3c((int *)(param_1 + 0x174),
                         *(undefined4 **)(*(int *)(param_1 + 0x170) + iVar6 * 0x30));
            uVar1 = *(uint *)(*(int *)(param_1 + 0x170) + 0x20 + iVar6 * 0x30);
            iVar2 = (int)uVar1 >> 1;
            if (iVar2 < 0) {
              iVar2 = iVar2 + (uint)((uVar1 & 1) != 0);
            }
            *(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar6 * 0x30) =
                 (param_5 - *(int *)(*(int *)(param_1 + 0x170) + 0xc + iVar6 * 0x30)) - iVar2;
            if (*(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar6 * 0x30) < 0) {
              *(undefined4 *)(*(int *)(param_1 + 0x170) + 0x1c + iVar6 * 0x30) = 0;
            }
            if (*(int *)(*(int *)(param_1 + 0x170) + 0x14 + iVar6 * 0x30) -
                *(int *)(*(int *)(param_1 + 0x170) + 0x20 + iVar6 * 0x30) <
                *(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar6 * 0x30)) {
              *(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar6 * 0x30) =
                   *(int *)(*(int *)(param_1 + 0x170) + 0x14 + iVar6 * 0x30) -
                   *(int *)(*(int *)(param_1 + 0x170) + 0x20 + iVar6 * 0x30);
            }
            *(char *)(*(int *)(param_1 + 0x170) + 0x19 + iVar6 * 0x30) =
                 (char)((*(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar6 * 0x30) * 100) /
                       (*(int *)(*(int *)(param_1 + 0x170) + 0x14 + iVar6 * 0x30) -
                       *(int *)(*(int *)(param_1 + 0x170) + 0x20 + iVar6 * 0x30)));
            func_0x00470928(param_1,*(int *)(param_1 + 0x170) + iVar6 * 0x30);
            func_0x0047008c(param_1,*(undefined4 *)(param_1 + 0x174),
                            *(undefined1 *)(*(int *)(param_1 + 0x170) + 0x19 + iVar6 * 0x30));
            FUN_0046fb20(param_1,extraout_EDX_02,extraout_ECX_02);
            break;
          }
        }
        else {
          FUN_0040edd0(param_5,param_4,&LStack_14);
          LVar7 = LStack_14;
          LVar9 = LStack_10;
          FUN_0040ede8(*(undefined4 *)(*(int *)(param_1 + 0x170) + 0xc + iVar6 * 0x30),
                       *(int *)(*(int *)(param_1 + 0x170) + 0x10 + iVar6 * 0x30) +
                       *(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar6 * 0x30),
                       *(int *)(*(int *)(param_1 + 0x170) + 0xc + iVar6 * 0x30) +
                       *(int *)(*(int *)(param_1 + 0x170) + 0x20 + iVar6 * 0x30),&RStack_24.left,
                       *(int *)(*(int *)(param_1 + 0x170) + 0x10 + iVar6 * 0x30) +
                       *(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar6 * 0x30) +
                       *(int *)(*(int *)(param_1 + 0x170) + 0x24 + iVar6 * 0x30));
          pt_03.y = LVar9;
          pt_03.x = LVar7;
          BVar3 = PtInRect(&RStack_24,pt_03);
          if (BVar3 != 0) {
            FUN_00403b3c((int *)(param_1 + 0x174),
                         *(undefined4 **)(*(int *)(param_1 + 0x170) + iVar6 * 0x30));
            *(undefined1 *)(param_1 + 0x1b1) = 1;
            *(int *)(param_1 + 0x1b4) = iVar6;
            *(int *)(param_1 + 0x1b8) =
                 (param_4 - *(int *)(*(int *)(param_1 + 0x170) + 0x10 + iVar6 * 0x30)) -
                 *(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar6 * 0x30);
            break;
          }
          FUN_0040edd0(param_5,param_4,&LStack_14);
          LVar7 = LStack_14;
          LVar9 = LStack_10;
          FUN_0040ede8(*(undefined4 *)(*(int *)(param_1 + 0x170) + 0xc + iVar6 * 0x30),
                       *(undefined4 *)(*(int *)(param_1 + 0x170) + 0x10 + iVar6 * 0x30),
                       *(int *)(*(int *)(param_1 + 0x170) + 0xc + iVar6 * 0x30) +
                       *(int *)(*(int *)(param_1 + 0x170) + 0x20 + iVar6 * 0x30),&RStack_24.left,
                       *(int *)(*(int *)(param_1 + 0x170) + 0x10 + iVar6 * 0x30) +
                       *(int *)(*(int *)(param_1 + 0x170) + 0x14 + iVar6 * 0x30));
          pt_04.y = LVar9;
          pt_04.x = LVar7;
          BVar3 = PtInRect(&RStack_24,pt_04);
          if (BVar3 != 0) {
            FUN_00403b3c((int *)(param_1 + 0x174),
                         *(undefined4 **)(*(int *)(param_1 + 0x170) + iVar6 * 0x30));
            uVar1 = *(uint *)(*(int *)(param_1 + 0x170) + 0x24 + iVar6 * 0x30);
            iVar2 = (int)uVar1 >> 1;
            if (iVar2 < 0) {
              iVar2 = iVar2 + (uint)((uVar1 & 1) != 0);
            }
            *(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar6 * 0x30) =
                 (param_4 - *(int *)(*(int *)(param_1 + 0x170) + 0x10 + iVar6 * 0x30)) - iVar2;
            if (*(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar6 * 0x30) < 0) {
              *(undefined4 *)(*(int *)(param_1 + 0x170) + 0x1c + iVar6 * 0x30) = 0;
            }
            if (*(int *)(*(int *)(param_1 + 0x170) + 0x14 + iVar6 * 0x30) -
                *(int *)(*(int *)(param_1 + 0x170) + 0x24 + iVar6 * 0x30) <
                *(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar6 * 0x30)) {
              *(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar6 * 0x30) =
                   *(int *)(*(int *)(param_1 + 0x170) + 0x14 + iVar6 * 0x30) -
                   *(int *)(*(int *)(param_1 + 0x170) + 0x24 + iVar6 * 0x30);
            }
            *(char *)(*(int *)(param_1 + 0x170) + 0x19 + iVar6 * 0x30) =
                 (char)((*(int *)(*(int *)(param_1 + 0x170) + 0x1c + iVar6 * 0x30) * 100) /
                       (*(int *)(*(int *)(param_1 + 0x170) + 0x14 + iVar6 * 0x30) -
                       *(int *)(*(int *)(param_1 + 0x170) + 0x24 + iVar6 * 0x30)));
            func_0x00470928(param_1,*(int *)(param_1 + 0x170) + iVar6 * 0x30);
            func_0x0047008c(param_1,*(undefined4 *)(param_1 + 0x174),
                            *(undefined1 *)(*(int *)(param_1 + 0x170) + 0x19 + iVar6 * 0x30));
            FUN_0046fb20(param_1,extraout_EDX_03,extraout_ECX_03);
            break;
          }
        }
        iVar6 = iVar6 + 1;
        iStack_c = iStack_c + -1;
      } while (iStack_c != 0);
    }
  }
  if (((cStack_5 == '\0') && (*(char *)(param_1 + 0x1b0) == '\0')) &&
     (*(char *)(param_1 + 0x1b1) == '\0')) {
    ReleaseCapture();
    FUN_0042d260(*(int *)(param_1 + 0x24),0x112,0xf012,0);
  }
  func_0x0046ff3c(param_1,*(undefined4 *)(param_1 + 0x174),cStack_5,param_4,param_5,uStack_6);
  return;
}

