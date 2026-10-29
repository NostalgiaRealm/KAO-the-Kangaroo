/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0045b2d0 FUN_0045b2d0
 * Signature and identifiers may be inferred. Body: 0045b2d0-0045b67f
 * Decompiler message: 
 */

undefined4 FUN_0045b2d0(char *param_1,int param_2,uint *param_3)

{
  int iVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined2 *puVar5;
  uint uVar6;
  uint uVar7;
  undefined2 *puVar8;
  int iVar9;
  undefined2 *puVar10;
  undefined4 *puVar11;
  char *pcVar12;
  undefined4 *puVar13;
  int local_414;
  uint local_410;
  int local_40c;
  int local_408;
  undefined4 local_404;
  undefined1 local_400 [1024];
  
  iVar3 = __strcmpi(param_1,(char *)&DAT_004cd6e0);
  if (iVar3 == 0) {
    return 0;
  }
  iVar3 = -1;
  pcVar12 = param_1;
  do {
    if (iVar3 == 0) break;
    iVar3 = iVar3 + -1;
    cVar2 = *pcVar12;
    pcVar12 = pcVar12 + 1;
  } while (cVar2 != '\0');
  if (iVar3 == -2) {
    return 0;
  }
  FUN_004b364e(local_400,s_misc_sky__s_bmp_004da508,param_1);
  thunk_FUN_004524a0(&local_414,&local_404,&local_410,&local_40c,local_400);
  *param_3 = local_40c << 0x10 | local_410;
  if (local_410 == 0x100) {
    if ((local_40c == 0x100) || (local_40c == 0x80)) goto LAB_0045b37c;
  }
  else if (local_410 == 0x200) {
    if (local_40c == 0x80) {
      iVar3 = thunk_FUN_0049a380(0x10000,0x6d,s_C__Tate_Tatuator_denis_asrc_misc_004da498);
      iVar9 = 0;
      if (0 < local_40c) {
        do {
          puVar11 = (undefined4 *)(iVar9 * local_410 + local_414);
          puVar13 = (undefined4 *)((int)(iVar9 * local_410) / 2 + iVar3);
          for (uVar6 = (uint)((int)local_410 / 2) >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
            *puVar13 = *puVar11;
            puVar11 = puVar11 + 1;
            puVar13 = puVar13 + 1;
          }
          for (uVar6 = (int)local_410 / 2 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
            *(undefined1 *)puVar13 = *(undefined1 *)puVar11;
            puVar11 = (undefined4 *)((int)puVar11 + 1);
            puVar13 = (undefined4 *)((int)puVar13 + 1);
          }
          uVar6 = (int)local_410 / 2;
          puVar11 = (undefined4 *)(iVar9 * local_410 + uVar6 + local_414);
          puVar13 = (undefined4 *)((int)((local_40c + iVar9) * local_410) / 2 + iVar3);
          for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
            *puVar13 = *puVar11;
            puVar11 = puVar11 + 1;
            puVar13 = puVar13 + 1;
          }
          iVar9 = iVar9 + 1;
          for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
            *(undefined1 *)puVar13 = *(undefined1 *)puVar11;
            puVar11 = (undefined4 *)((int)puVar11 + 1);
            puVar13 = (undefined4 *)((int)puVar13 + 1);
          }
        } while (iVar9 < local_40c);
      }
      thunk_FUN_0049a740(local_414,0x72,s_C__Tate_Tatuator_denis_asrc_misc_004da498);
      local_410 = (int)local_410 >> 1;
      local_40c = local_40c << 1;
      local_414 = iVar3;
      goto LAB_0045b37c;
    }
  }
  else if ((local_410 == 500) && (local_40c == 0x80)) {
    iVar3 = thunk_FUN_0049a380(0x10000,0x7d,s_C__Tate_Tatuator_denis_asrc_misc_004da498);
    iVar9 = 0;
    if (0 < local_40c) {
      puVar10 = (undefined2 *)(iVar3 + 0xfd);
      do {
        puVar5 = (undefined2 *)(local_414 + iVar9 * local_410 + -3 + ((int)local_410 / 2) * 2);
        *(undefined2 *)((int)puVar10 + -0xfd) = *puVar5;
        *(undefined1 *)((int)puVar10 + -0xfb) = *(undefined1 *)(puVar5 + 1);
        puVar11 = (undefined4 *)(iVar9 * local_410 + local_414);
        puVar13 = (undefined4 *)(puVar10 + -0x7d);
        for (uVar6 = (uint)((int)local_410 / 2) >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
          *puVar13 = *puVar11;
          puVar11 = puVar11 + 1;
          puVar13 = puVar13 + 1;
        }
        for (uVar6 = (int)local_410 / 2 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
          *(undefined1 *)puVar13 = *(undefined1 *)puVar11;
          puVar11 = (undefined4 *)((int)puVar11 + 1);
          puVar13 = (undefined4 *)((int)puVar13 + 1);
        }
        puVar5 = (undefined2 *)((int)local_410 / 2 + local_414 + iVar9 * local_410);
        *puVar10 = *puVar5;
        *(undefined1 *)(puVar10 + 1) = *(undefined1 *)(puVar5 + 1);
        puVar5 = (undefined2 *)((int)local_410 / 2 + -3 + local_414 + iVar9 * local_410);
        puVar8 = (undefined2 *)((iVar9 + local_40c) * 0x100 + iVar3);
        *puVar8 = *puVar5;
        *(undefined1 *)(puVar8 + 1) = *(undefined1 *)(puVar5 + 1);
        uVar6 = (int)local_410 / 2;
        puVar11 = (undefined4 *)(iVar9 * local_410 + uVar6 + local_414);
        puVar13 = (undefined4 *)((iVar9 + local_40c) * 0x100 + 3 + iVar3);
        for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
          *puVar13 = *puVar11;
          puVar11 = puVar11 + 1;
          puVar13 = puVar13 + 1;
        }
        puVar10 = puVar10 + 0x80;
        for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
          *(undefined1 *)puVar13 = *(undefined1 *)puVar11;
          puVar11 = (undefined4 *)((int)puVar11 + 1);
          puVar13 = (undefined4 *)((int)puVar13 + 1);
        }
        iVar1 = iVar9 + local_40c;
        puVar8 = (undefined2 *)(iVar9 * local_410 + local_414);
        iVar9 = iVar9 + 1;
        puVar5 = (undefined2 *)(iVar1 * 0x100 + 0xfd + iVar3);
        *puVar5 = *puVar8;
        *(undefined1 *)(puVar5 + 1) = *(undefined1 *)(puVar8 + 1);
      } while (iVar9 < local_40c);
    }
    local_408 = iVar3;
    thunk_FUN_0049a740(local_414,0x87,s_C__Tate_Tatuator_denis_asrc_misc_004da498);
    local_410 = 0x100;
    local_40c = 0x100;
    local_414 = iVar3;
    goto LAB_0045b37c;
  }
  thunk_FUN_0042ec60(s__s__sky_texture_must_be_256x256__004da4c8,param_1,500);
LAB_0045b37c:
  thunk_FUN_00499fd0(&local_414,local_404,&local_410,&local_40c,param_2 != 0);
  uVar4 = (*DAT_005ccdb4)(local_410,local_40c,local_414,local_404,param_2 != 0,0);
  thunk_FUN_0049a740(local_414,0x94,s_C__Tate_Tatuator_denis_asrc_misc_004da498);
  thunk_FUN_0049a740(local_404,0x94,s_C__Tate_Tatuator_denis_asrc_misc_004da498);
  return uVar4;
}

