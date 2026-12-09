/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00454590 FUN_00454590
 * Signature and identifiers may be inferred. Body: 00454590-00454873
 * Decompiler message: 
 */

void FUN_00454590(int *param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5,
                 undefined4 param_6)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  char *pcVar4;
  undefined4 uVar5;
  byte *pbVar6;
  byte *pbVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  undefined4 *puVar11;
  byte *pbVar12;
  char *pcVar13;
  bool bVar14;
  uint local_c34;
  uint local_c30;
  int local_c2c;
  byte *local_c28;
  undefined1 local_c24 [24];
  char local_c0c [1024];
  undefined1 local_80c [1024];
  byte local_40c [1024];
  void *local_c;
  code *pcStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  pcStack_8 = reviewed_callback_004c522b;
  local_c = ExceptionList;
  local_c34 = 0;
  local_c2c = 0;
  ExceptionList = &local_c;
  iVar3 = thunk_FUN_0049a380(0x200,0x93,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  *param_1 = iVar3;
  FUN_004b364e(local_80c,s__s_s_at_004d58ac,param_2,param_3);
  thunk_FUN_004a4870(local_80c,0,1);
  local_4 = 0;
  cVar2 = thunk_FUN_004a4b30(local_c0c,0x400);
  if (cVar2 != '\0') {
    local_c30 = 0;
    do {
      if (0x1ff < local_c30) {
        thunk_FUN_004a4a50(local_c24,s_too_many_frames__004d5898);
      }
      pcVar4 = _strchr(local_c0c,0x3a);
      if (pcVar4 == (char *)0x0) {
        thunk_FUN_004a4a50(local_c24,s_____expected__004d5884);
      }
      uVar8 = 0xffffffff;
      puVar11 = (undefined4 *)(*param_1 + local_c30);
      *pcVar4 = '\0';
      pcVar13 = local_c0c;
      do {
        if (uVar8 == 0) break;
        uVar8 = uVar8 - 1;
        cVar2 = *pcVar13;
        pcVar13 = pcVar13 + 1;
      } while (cVar2 != '\0');
      if (0xf < ~uVar8 - 1) {
        thunk_FUN_004a4a50(local_c24,s_file_prefix_too_long__004d5868);
      }
      uVar5 = thunk_FUN_0042ef00(pcVar4 + 1);
      iVar3 = FUN_004b31fd(uVar5);
      puVar11[1] = iVar3;
      if (iVar3 < 1) {
        thunk_FUN_004a4a50(local_c24,s_no_delay__004d585c);
      }
      pbVar6 = (byte *)thunk_FUN_0042ef00(local_c0c);
      local_c2c = local_c2c + puVar11[1];
      uVar8 = 0;
      if (local_c30 != 0) {
        pbVar7 = local_40c;
        pbVar12 = pbVar6;
        local_c28 = pbVar7;
LAB_00454712:
        do {
          bVar1 = *pbVar7;
          bVar14 = bVar1 < *pbVar12;
          if (bVar1 == *pbVar12) {
            if (bVar1 != 0) {
              bVar1 = pbVar7[1];
              bVar14 = bVar1 < pbVar12[1];
              if (bVar1 != pbVar12[1]) goto LAB_00454736;
              pbVar7 = pbVar7 + 2;
              pbVar12 = pbVar12 + 2;
              if (bVar1 != 0) goto LAB_00454712;
            }
            iVar3 = 0;
          }
          else {
LAB_00454736:
            iVar3 = (1 - (uint)bVar14) - (uint)(bVar14 != 0);
          }
          if (iVar3 == 0) {
            *puVar11 = *(undefined4 *)(*param_1 + uVar8 * 8);
            break;
          }
          uVar8 = uVar8 + 1;
          pbVar7 = local_c28 + 0x10;
          pbVar12 = pbVar6;
          local_c28 = pbVar7;
        } while (uVar8 < local_c34);
      }
      if (uVar8 == local_c34) {
        FUN_004b364e(local_80c,s__s__s_004d5854,param_3,pbVar6);
        uVar5 = thunk_FUN_00453440(local_80c,param_2,param_4 != 0,param_5 == 0,param_6);
        *puVar11 = uVar5;
      }
      uVar9 = 0xffffffff;
      do {
        pbVar7 = pbVar6;
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        pbVar7 = pbVar6 + 1;
        bVar1 = *pbVar6;
        pbVar6 = pbVar7;
      } while (bVar1 != 0);
      uVar9 = ~uVar9;
      pbVar6 = pbVar7 + -uVar9;
      pbVar7 = local_40c + uVar8 * 0x10;
      for (uVar10 = uVar9 >> 2; uVar10 != 0; uVar10 = uVar10 - 1) {
        *(undefined4 *)pbVar7 = *(undefined4 *)pbVar6;
        pbVar6 = pbVar6 + 4;
        pbVar7 = pbVar7 + 4;
      }
      local_c34 = local_c34 + 1;
      for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
        *pbVar7 = *pbVar6;
        pbVar6 = pbVar6 + 1;
        pbVar7 = pbVar7 + 1;
      }
      local_c30 = local_c30 + 8;
      cVar2 = thunk_FUN_004a4b30(local_c0c,0x400);
    } while (cVar2 != '\0');
    if (local_c34 != 0) goto LAB_00454835;
  }
  thunk_FUN_004a4a50(local_c24,s_no_animation__004d5844);
LAB_00454835:
  local_4 = 0xffffffff;
  param_1[2] = local_c2c;
  param_1[1] = local_c34;
  thunk_FUN_004a4a00();
  ExceptionList = local_c;
  return;
}

