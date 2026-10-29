/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401aa0 thunk_FUN_00460e80
 * Signature and identifiers may be inferred. Body: 00401aa0-00401aa4
 * Decompiler message: 
 */

void thunk_FUN_00460e80(char *param_1)

{
  char *pcVar1;
  int *piVar2;
  char cVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  undefined4 uVar7;
  int iVar8;
  char *pcVar9;
  char *pcVar10;
  char *pcVar11;
  undefined4 *puVar12;
  undefined1 auStack_800 [1024];
  undefined1 auStack_400 [1024];
  
  iVar8 = 0;
  DAT_00566a20 = 0;
  if (0 < DAT_00566248) {
    puVar12 = &DAT_00566c80;
    do {
      iVar4 = __strcmpi((char *)*puVar12,param_1);
      if (iVar4 == 0) {
        if (puVar12[2] != 0) {
          thunk_FUN_0042ebd0(s_animdef___s__duplicated_access_004db030);
        }
        pcVar9 = (char *)puVar12[1];
        puVar12[2] = 1;
        goto LAB_00460ee5;
      }
      iVar8 = iVar8 + 1;
      puVar12 = puVar12 + 3;
    } while (iVar8 < DAT_00566248);
  }
  if (iVar8 == DAT_00566248) {
    thunk_FUN_0042ec60(s_ANIMDEF__Variable___s__not_found_004db058,param_1);
  }
  pcVar9 = (char *)0x0;
LAB_00460ee5:
  cVar3 = *pcVar9;
  while( true ) {
    if (cVar3 == '\0') {
      return;
    }
    pcVar5 = _strchr(pcVar9,0x2c);
    if (pcVar5 != (char *)0x0) {
      *pcVar5 = '\0';
    }
    pcVar9 = (char *)thunk_FUN_0042ef00(pcVar9);
    if (0x10 < DAT_00566a20 + 1U) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__too_many_idle_anims_004db234,param_1);
    }
    iVar8 = DAT_00566a20;
    piVar2 = &DAT_005668c8 + DAT_00566a20 * 3;
    iVar4 = thunk_FUN_00413e50(&DAT_005660d0,pcVar9);
    *piVar2 = iVar4;
    if (iVar4 < 0) {
      cVar3 = *pcVar9;
      pcVar10 = pcVar9;
      while ((cVar3 != '\0' && (cVar3 != ':'))) {
        pcVar11 = pcVar10 + 1;
        pcVar10 = pcVar10 + 1;
        cVar3 = *pcVar11;
      }
      *pcVar10 = '\0';
      pcVar9 = (char *)thunk_FUN_0042ef00(pcVar9);
      if (pcVar10 != (char *)0x0) {
        pcVar10 = pcVar10 + 1;
      }
      cVar3 = *pcVar10;
      pcVar11 = pcVar10;
      while ((cVar3 != '\0' && (cVar3 != ':'))) {
        pcVar6 = pcVar11 + 1;
        pcVar11 = pcVar11 + 1;
        cVar3 = *pcVar6;
      }
      *pcVar11 = '\0';
      pcVar10 = (char *)thunk_FUN_0042ef00(pcVar10);
      if (pcVar11 != (char *)0x0) {
        pcVar11 = pcVar11 + 1;
      }
      pcVar6 = (char *)thunk_FUN_0042ef00(pcVar11);
      iVar4 = FUN_004b3340((int)*pcVar6);
      pcVar11 = pcVar6;
      while (iVar4 != 0) {
        pcVar1 = pcVar11 + 1;
        pcVar11 = pcVar11 + 1;
        iVar4 = FUN_004b3340((int)*pcVar1);
      }
      if ((((*pcVar9 == '\0') || (*pcVar10 == '\0')) || (*pcVar6 == '\0')) || (*pcVar11 != '\0')) {
        thunk_FUN_0042ec60(s_ANIMDEF___s__bad_idle_anim___i_p_004db204,param_1,DAT_00566a20);
      }
      iVar4 = thunk_FUN_00413e50(&DAT_005660d0,pcVar9);
      *piVar2 = iVar4;
      if (iVar4 < 0) {
        thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,param_1,pcVar9);
      }
      if ((int)(&DAT_00565d5c)[*piVar2] <= (int)(&DAT_005668d0)[iVar8 * 3]) {
        thunk_FUN_0042ec60(s_ANIMDEF___s__start_frame__s__i_o_004db1c4,param_1,pcVar9,pcVar6,
                           (&DAT_00565d5c)[*piVar2]);
      }
      uVar7 = thunk_FUN_0049a380(0xc0,0x75b,s_C__Tate_Tatuator_denis_asrc_nin__004daf78);
      (&DAT_005668cc)[iVar8 * 3] = uVar7;
      if (DAT_00559c9c == 0) {
        FUN_004b364e(auStack_400,s_charact_denis_win__s_output_bin_004db150,pcVar10);
        pcVar9 = s_charact_denis_win__s_texture_004db12c;
      }
      else {
        FUN_004b364e(auStack_400,s_charact_denis_dc__s_output_bin_004db19c,pcVar10);
        pcVar9 = s_charact_denis_dc__s_texture_004db178;
      }
      FUN_004b364e(auStack_800,pcVar9,pcVar10);
      thunk_FUN_0040fb60((&DAT_005668cc)[iVar8 * 3],auStack_400,auStack_800,0);
      if (*(int *)((&DAT_005668cc)[iVar8 * 3] + 0x30) == 0) {
        thunk_FUN_0042ec60(s_ANIMDEF___s__Mesh___s__has_zero_f_004db0fc,param_1,pcVar10);
      }
    }
    else {
      (&DAT_005668cc)[iVar8 * 3] = 0;
      (&DAT_005668d0)[iVar8 * 3] = 0;
    }
    DAT_00566a20 = DAT_00566a20 + 1;
    if (pcVar5 == (char *)0x0) break;
    cVar3 = pcVar5[1];
    pcVar9 = pcVar5 + 1;
  }
  return;
}

