// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004973e0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004973e0(int param_1,int param_2)

{
  byte bVar1;
  float fVar2;
  undefined4 uVar3;
  short sVar4;
  int iVar5;
  uint uVar6;
  float *pfVar7;
  float *pfVar8;
  short sVar9;
  float local_280;
  float local_27c;
  undefined4 local_278;
  float local_270;
  float local_26c;
  undefined4 local_268;
  float local_260;
  float local_25c;
  undefined4 local_258;
  float local_250;
  float local_24c;
  undefined4 local_248;
  float local_240 [7];
  int aiStack_224 [5];
  float local_210;
  float local_20c;
  float local_1f0;
  float local_1ec;
  float local_1d0;
  float local_1cc;
  undefined1 local_1c0 [64];
  undefined1 local_180 [8];
  uint auStack_178 [30];
  float local_100 [64];
  
  if (param_2 != 0) {
    pfVar8 = (float *)(param_1 + 4);
    do {
      if ((*(byte *)((int)pfVar8 + 0x3b) & 1) != 0) {
        local_278 = 0;
        DAT_00632ccc = DAT_00632ccc + 1;
        local_268 = 0;
        local_258 = 0;
        local_248 = 0;
        local_280 = pfVar8[-1] - pfVar8[6] * _DAT_004c714c;
        local_27c = pfVar8[7] * _DAT_004c714c + *pfVar8;
        local_270 = pfVar8[6] * _DAT_004c714c + pfVar8[-1];
        local_25c = *pfVar8 - pfVar8[7] * _DAT_004c714c;
        bVar1 = *(byte *)((int)pfVar8 + 0x3b);
        if ((bVar1 & 4) == 0) {
          uVar6 = (uint)*(ushort *)(pfVar8 + 0xd);
        }
        else {
          uVar6 = -DAT_0057d774;
        }
        if ((bVar1 & 8) == 0) {
          sVar9 = *(short *)((int)pfVar8 + 0x36);
        }
        else {
          sVar9 = -DAT_0057d774._2_2_;
        }
        if ((bVar1 & 0x10) == 0) {
          sVar4 = *(short *)(pfVar8 + 0xe);
        }
        else {
          sVar4 = -DAT_0057d778;
        }
        local_26c = local_27c;
        local_260 = local_270;
        local_250 = local_280;
        local_24c = local_25c;
        thunk_FUN_0042d040(local_1c0,CONCAT22((short)((uint)local_25c >> 0x10),sVar4));
        thunk_FUN_0042d0c0(local_1c0,uVar6);
        thunk_FUN_0042d230(local_1c0,sVar9);
        thunk_FUN_0042cef0(local_1c0,pfVar8 + 2);
        thunk_FUN_0042cbd0(local_1c0,local_1c0,&DAT_0057d728);
        thunk_FUN_00494f00(local_180,&local_280,local_1c0,4);
        if ((auStack_178[4] & auStack_178[0x1c] & auStack_178[0x14] & auStack_178[0xc]) == 0) {
          fVar2 = pfVar8[0xc];
          iVar5 = 0;
          do {
            *(undefined1 **)((int)aiStack_224 + iVar5) = local_180 + iVar5;
            uVar3 = *(undefined4 *)((int)auStack_178 + iVar5 + 8);
            *(float *)((int)aiStack_224 + iVar5 + -4) = fVar2;
            *(undefined4 *)((int)local_240 + iVar5) = uVar3;
            *(undefined4 *)((int)local_240 + iVar5 + 4) =
                 *(undefined4 *)((int)auStack_178 + iVar5 + 0xc);
            *(undefined4 *)((int)local_240 + iVar5 + 0xc) =
                 *(undefined4 *)((int)auStack_178 + iVar5 + 4);
            *(undefined4 *)((int)local_240 + iVar5 + 8) = *(undefined4 *)((int)auStack_178 + iVar5);
            iVar5 = iVar5 + 0x20;
          } while (iVar5 < 0x80);
          local_240[4] = pfVar8[8];
          local_240[5] = pfVar8[9];
          local_210 = pfVar8[10];
          local_1ec = pfVar8[0xb];
          local_1d0 = pfVar8[8];
          local_20c = local_240[5];
          local_1f0 = local_210;
          local_1cc = local_1ec;
          if (((auStack_178[0x1c] | auStack_178[0x14] | auStack_178[0xc] | auStack_178[4]) & 0x10)
              == 0) {
            uVar6 = 4;
            pfVar7 = local_240;
          }
          else {
            uVar6 = thunk_FUN_00495520(local_100,local_240,4,1);
            pfVar7 = local_100;
            if (uVar6 < 3) goto LAB_0049765a;
          }
          (*DAT_005ccda8)(3,pfVar8[5]);
          (*DAT_005ccda8)(5,*(undefined1 *)((int)pfVar8 + 0x3a));
          thunk_FUN_00439550(pfVar7,uVar6);
        }
      }
LAB_0049765a:
      pfVar8 = pfVar8 + 0x10;
      param_2 = param_2 + -1;
    } while (param_2 != 0);
  }
  return;
}


