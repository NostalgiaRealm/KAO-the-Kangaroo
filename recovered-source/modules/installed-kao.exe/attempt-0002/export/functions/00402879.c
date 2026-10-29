/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402879 thunk_FUN_00473cf0
 * Signature and identifiers may be inferred. Body: 00402879-0040287d
 * Decompiler message: 
 */

void __thiscall thunk_FUN_00473cf0(int param_1,int param_2)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  int iVar4;
  undefined4 *puVar5;
  int iVar6;
  int iVar7;
  byte *pbVar8;
  bool bVar9;
  int iStack_8;
  
  if (param_2 == 0) {
    iVar2 = FUN_004b4199(*(undefined4 *)(param_1 + 0xc),&DAT_004d2918);
  }
  else {
    iVar2 = thunk_FUN_0049af10(*(undefined4 *)(param_1 + 0xc),0,0x161,
                               s_C__Tate_Tatuator_denis_asrc_pars_004dc7a4);
  }
  if (iVar2 == 0) {
    thunk_FUN_0042ec60(s_Cannot_create_file___s___004dc82c,*(undefined4 *)(param_1 + 0xc));
  }
  FUN_004b4122(iVar2,s____file___s_004dc81c,*(undefined4 *)(param_1 + 0xc));
  FUN_004b4122(iVar2,&DAT_004d0584);
  iStack_8 = 0;
  if (0 < *(int *)(param_1 + 4)) {
    do {
      iVar7 = iStack_8 * 0x10 + *(int *)(param_1 + 8);
      if (iStack_8 == 0) {
        pbVar3 = *(byte **)(iVar7 + 0xc);
        pbVar8 = &DAT_00522c90;
        do {
          bVar1 = *pbVar3;
          bVar9 = bVar1 < *pbVar8;
          if (bVar1 != *pbVar8) {
LAB_00473db8:
            iVar4 = (1 - (uint)bVar9) - (uint)(bVar9 != 0);
            goto LAB_00473dbd;
          }
          if (bVar1 == 0) break;
          bVar1 = pbVar3[1];
          bVar9 = bVar1 < pbVar8[1];
          if (bVar1 != pbVar8[1]) goto LAB_00473db8;
          pbVar3 = pbVar3 + 2;
          pbVar8 = pbVar8 + 2;
        } while (bVar1 != 0);
        iVar4 = 0;
LAB_00473dbd:
        if (iVar4 != 0) goto LAB_00473dc1;
      }
      else {
LAB_00473dc1:
        FUN_004b4122(iVar2,s___s__004dc814,*(undefined4 *)(iVar7 + 0xc));
      }
      iVar4 = 0;
      if (0 < *(int *)(iVar7 + 4)) {
        iVar6 = 0;
        do {
          puVar5 = (undefined4 *)(iVar6 + *(int *)(iVar7 + 8));
          FUN_004b4122(iVar2,s___20s____s_004dc804,*puVar5,puVar5[1]);
          iVar4 = iVar4 + 1;
          iVar6 = iVar6 + 0xc;
        } while (iVar4 < *(int *)(iVar7 + 4));
      }
      iStack_8 = iStack_8 + 1;
    } while (iStack_8 < *(int *)(param_1 + 4));
  }
  if (param_2 == 0) {
    FUN_004b40cc(iVar2);
    return;
  }
  thunk_FUN_0049aa80(iVar2,0x16f,s_C__Tate_Tatuator_denis_asrc_pars_004dc7a4);
  return;
}

