/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004028e7 thunk_FUN_00451ed0
 * Signature and identifiers may be inferred. Body: 004028e7-004028eb
 * Decompiler message: 
 */

void thunk_FUN_00451ed0(undefined *param_1)

{
  char cVar1;
  code *pcVar2;
  int iVar3;
  byte *pbVar4;
  undefined *puVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  char *pcVar9;
  uint uVar10;
  char *pcVar11;
  undefined1 auStack_80c [1024];
  char acStack_40c [1024];
  undefined4 uStack_c;
  undefined4 uStack_8;
  
  if (DAT_0055ac64 == 0) {
    pcVar2 = (code *)swi(3);
    (*pcVar2)();
    return;
  }
  (*DAT_005ccd88)(0,0xff000000,0xff000000);
  puVar5 = param_1;
  if (param_1 != (undefined *)0x0) {
    iVar3 = FUN_004c0fb0(param_1,s_bonus_004d4ec8,5);
    if (iVar3 == 0) {
      uVar6 = 0xffffffff;
      pcVar9 = s_misc_bonus_bmp_004d4eb4;
      do {
        pcVar11 = pcVar9;
        if (uVar6 == 0) break;
        uVar6 = uVar6 - 1;
        pcVar11 = pcVar9 + 1;
        cVar1 = *pcVar9;
        pcVar9 = pcVar11;
      } while (cVar1 != '\0');
      uVar6 = ~uVar6;
      pcVar9 = pcVar11 + -uVar6;
      pcVar11 = acStack_40c;
      for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
        *(undefined4 *)pcVar11 = *(undefined4 *)pcVar9;
        pcVar9 = pcVar9 + 4;
        pcVar11 = pcVar11 + 4;
      }
      for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
        *pcVar11 = *pcVar9;
        pcVar9 = pcVar9 + 1;
        pcVar11 = pcVar11 + 1;
      }
    }
    else {
      FUN_004b364e(acStack_40c,s_world__s_loading_bmp_004d4e98,puVar5);
    }
    iVar3 = thunk_FUN_0049b240(acStack_40c);
    if (iVar3 != 0) {
      thunk_FUN_00452710(&param_1,&uStack_8,&uStack_c,acStack_40c);
      thunk_FUN_004479d0(DAT_00522d70,DAT_00632c88,DAT_00628c74,param_1,0,uStack_8,uStack_c);
      uVar10 = 0;
      uVar6 = DAT_00632c88;
      uVar7 = DAT_00628c74;
      if (DAT_00628c74 != 0) {
        do {
          uVar8 = 0;
          pbVar4 = (byte *)(DAT_00522d70 + uVar6 * uVar10 * 4);
          if (uVar6 != 0) {
            do {
              *pbVar4 = *pbVar4 >> 1;
              pbVar4[1] = pbVar4[1] >> 1;
              pbVar4[2] = pbVar4[2] >> 1;
              pbVar4[3] = pbVar4[3] >> 1;
              uVar8 = uVar8 + 1;
              pbVar4 = pbVar4 + 4;
              uVar6 = DAT_00632c88;
              uVar7 = DAT_00628c74;
            } while (uVar8 < DAT_00632c88);
          }
          uVar10 = uVar10 + 2;
        } while (uVar10 < uVar7);
      }
      thunk_FUN_004471e0(DAT_00522d70,0,uVar6,uVar7,0,0,uVar6,1);
      thunk_FUN_0049a740(param_1,300,s_C__Tate_Tatuator_denis_asrc_leve_004d4e68);
    }
  }
  (*DAT_005ccd90)();
  (*DAT_005ccda8)(5,2);
  (*DAT_005ccda8)(2,8);
  (*DAT_005ccda8)(1,0);
  (*DAT_005ccda8)(4,1);
  thunk_FUN_00451800(auStack_80c,s__Loading__004d2dd4,&DAT_004d2de0);
  thunk_FUN_00457bf0(auStack_80c,600,400,0x3f19999a,0x3f19999a,2,0xffffffff,1,0,0);
  if (DAT_00557d90 != 0) {
    if (puVar5 == (undefined *)0x0) {
      puVar5 = &DAT_004d4e60;
    }
    thunk_FUN_00457bf0(puVar5,600,100,0x3f19999a,0x3f19999a,2,0xffffffff,1,0,0);
  }
  (*DAT_005ccd94)();
  (*DAT_005ccd50)();
  return;
}

