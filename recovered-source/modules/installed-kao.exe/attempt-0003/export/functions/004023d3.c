/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004023d3 thunk_FUN_0043c040
 * Signature and identifiers may be inferred. Body: 004023d3-004023d7
 * Decompiler message: 
 */

void thunk_FUN_0043c040(int param_1)

{
  undefined4 uVar1;
  bool bVar2;
  bool bVar3;
  char cVar4;
  int iVar5;
  uint uVar6;
  char cVar7;
  undefined *puVar8;
  undefined4 uVar9;
  float fStack_5c;
  uint uStack_58;
  undefined1 auStack_40 [64];
  
  (*DAT_005ccda8)(0x11,0);
  if (param_1 == 0) {
    uVar9 = 0;
  }
  else {
    uVar9 = 2;
  }
  (*DAT_005ccda8)(5,uVar9);
  uStack_58 = 0;
  if (DAT_0053eb78 != 0) {
    puVar8 = &DAT_0052b377;
    do {
      if (param_1 == 0) {
        if ((puVar8[-0x7f] == '\0') && (puVar8[-0x7e] != '\0')) {
          cVar4 = __ftol();
          puVar8[1] = cVar4;
          puVar8[2] = cVar4;
          if (cVar4 == '\0') goto LAB_0043c0c3;
          uVar6 = (uint)(cVar4 != -1);
        }
        else {
LAB_0043c0c3:
          uVar6 = 0xffffffff;
        }
        puVar8[-0x7d] = (char)uVar6;
        if ((int)uVar6 < 0) {
          *(undefined4 *)(puVar8 + 0x101) = 0;
        }
        else {
          *(undefined4 *)(puVar8 + 0xf5) = *(undefined4 *)(puVar8 + -0x3b);
          *(undefined4 *)(puVar8 + 0xf9) = *(undefined4 *)(puVar8 + -0x37);
          *(undefined4 *)(puVar8 + 0xfd) = *(undefined4 *)(puVar8 + -0x33);
          uVar9 = thunk_FUN_00444d60(puVar8 + 0xf5,puVar8 + 0xd9,1,0x41200000);
          *(undefined4 *)(puVar8 + 0x101) = uVar9;
        }
      }
      cVar4 = puVar8[-0x7d];
      if (-1 < cVar4) {
        if (((*(int *)(*(int *)(puVar8 + -0x77) + 0xac) == 0) || (param_1 != 1)) ||
           (bVar3 = true, cVar4 != '\0')) {
          bVar3 = false;
        }
        if ((param_1 == cVar4) || (bVar3)) {
          thunk_FUN_004173b0(*(int *)(puVar8 + -0x77),puVar8[1]);
          thunk_FUN_00417410(*(undefined4 *)(puVar8 + -0x77),*(undefined4 *)(puVar8 + 0xd1),
                             *(undefined4 *)(puVar8 + 0xd5));
          thunk_FUN_004173d0(*(undefined4 *)(puVar8 + -0x77),puVar8[-1],puVar8[-2],puVar8[-3]);
          thunk_FUN_00415ad0(*(undefined4 *)(puVar8 + -0x77),*(undefined4 *)(puVar8 + -0xf));
          uVar9 = *(undefined4 *)(*(int *)(puVar8 + -0x77) + 0x18);
          *(undefined4 *)(*(int *)(puVar8 + -0x77) + 0x18) = *(undefined4 *)(puVar8 + -0xb);
          if (*(int *)(puVar8 + -0x13) == 0) {
            fStack_5c = 0.0;
          }
          else {
            fStack_5c = (float)*(uint *)(puVar8 + -0x17) / (float)*(int *)(puVar8 + -0x13);
          }
          cVar7 = (-(puVar8[-0x7d] != '\0') & 2U) + 1;
          if ((param_1 == cVar4) &&
             (iVar5 = thunk_FUN_00413a60(*(undefined4 *)(puVar8 + -0x77),
                                         *(undefined4 *)(puVar8 + -0x1f),
                                         *(undefined4 *)(puVar8 + -0x27),
                                         *(undefined4 *)(puVar8 + -0x1b),
                                         *(undefined4 *)(puVar8 + -0x23),fStack_5c,puVar8 + -0x6f,0,
                                         cVar7), iVar5 == 0)) {
            puVar8[-0x7d] = 0xff;
          }
          if ((*(int *)(puVar8 + 0x101) == 0) ||
             ((*(byte *)(*(int *)(puVar8 + 0xe9) + 0x19) & 0x20) == 0)) {
            bVar2 = false;
          }
          else {
            bVar2 = true;
          }
          if ((param_1 == (char)puVar8[-0x7d]) && (bVar2)) {
            thunk_FUN_0042db20(auStack_40,*(undefined4 *)(puVar8 + 0xf9));
            thunk_FUN_0042cbd0(auStack_40,auStack_40,&DAT_0057d728);
            thunk_FUN_00494f00(*(undefined4 *)(puVar8 + -7),*(undefined4 *)(puVar8 + -0xf),
                               auStack_40,**(undefined4 **)(puVar8 + -0x77));
            uVar1 = *(undefined4 *)(*(int *)(puVar8 + -0x77) + 0x18);
            *(undefined4 *)(*(int *)(puVar8 + -0x77) + 0x18) = *(undefined4 *)(puVar8 + -7);
            thunk_FUN_00413f60(*(undefined4 *)(puVar8 + -0x77),1,puVar8[1],cVar7);
            *(undefined4 *)(*(int *)(puVar8 + -0x77) + 0x18) = uVar1;
          }
          if ((bVar3) && (thunk_FUN_00413f60(*(undefined4 *)(puVar8 + -0x77),0,puVar8[1],2), bVar2))
          {
            uVar1 = *(undefined4 *)(*(int *)(puVar8 + -0x77) + 0x18);
            *(undefined4 *)(*(int *)(puVar8 + -0x77) + 0x18) = *(undefined4 *)(puVar8 + -7);
            thunk_FUN_00413f60(*(undefined4 *)(puVar8 + -0x77),1,puVar8[1],2);
            *(undefined4 *)(*(int *)(puVar8 + -0x77) + 0x18) = uVar1;
          }
          thunk_FUN_00415ad0(*(undefined4 *)(puVar8 + -0x77),0);
          *(undefined4 *)(*(int *)(puVar8 + -0x77) + 0x18) = uVar9;
        }
      }
      uStack_58 = uStack_58 + 1;
      puVar8 = puVar8 + 400;
    } while (uStack_58 < DAT_0053eb78);
  }
  (*DAT_005ccda8)(5,0);
  (*DAT_005ccda8)(0x11,1);
  return;
}

