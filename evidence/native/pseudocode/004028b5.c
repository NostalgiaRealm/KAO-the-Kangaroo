// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004028b5

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0040fb60(int *param_1,char *param_2,int param_3,int param_4)

{
  undefined4 uVar1;
  float fVar2;
  bool bVar3;
  int iVar4;
  ushort *puVar5;
  int iVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  int iVar9;
  float *pfVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  uint uVar14;
  int *piVar15;
  int *piVar16;
  float *pfVar17;
  ushort *puVar18;
  float10 fVar19;
  undefined4 uVar20;
  char *pcVar21;
  int iStack_a0;
  int iStack_9c;
  int iStack_98;
  int iStack_94;
  float fStack_8c;
  ushort uStack_88;
  undefined1 uStack_86;
  undefined1 uStack_85;
  undefined4 uStack_84;
  ushort uStack_80;
  undefined1 uStack_7e;
  undefined1 uStack_7d;
  undefined4 uStack_7c;
  int iStack_78;
  int iStack_74;
  uint uStack_70;
  uint uStack_6c;
  uint uStack_68;
  int iStack_64;
  int iStack_60;
  int iStack_5c;
  int iStack_58;
  int aiStack_54 [10];
  int iStack_2c;
  int aiStack_28 [9];
  int iStack_4;
  
  piVar16 = param_1;
  for (iVar11 = 0x30; iVar11 != 0; iVar11 = iVar11 + -1) {
    *piVar16 = 0;
    piVar16 = piVar16 + 1;
  }
  *(undefined1 *)((int)param_1 + 0xa9) = 0;
  *(undefined1 *)((int)param_1 + 0xaa) = 0;
  *(undefined1 *)(param_1 + 0x2a) = 0;
  iVar11 = 0;
  param_1[0x29] = -1;
  if (param_3 == 0) {
    param_1[10] = 0;
  }
  else {
    iVar4 = thunk_FUN_00453440(param_3,&DAT_00522c90,param_4 != 0,0,param_1 != (int *)&DAT_005660d0)
    ;
    param_1[10] = iVar4;
  }
  pcVar21 = s_C__Tate_Tatuator_denis_asrc_anim_004ce158;
  uVar20 = 0x109;
  param_1[0xb] = 0;
  iVar4 = __strcmpi(param_2,s_charact_PCHLA_output_bin_004ce138);
  iVar4 = thunk_FUN_0049ac00(param_2,(-(uint)(iVar4 != 0) & 0xe7e7e7e9) + 0x18181818,uVar20,pcVar21)
  ;
  thunk_FUN_0049a830(&iStack_78,0x4c,iVar4,0x10b,s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
  if (iStack_78 != 0x64333854) {
    thunk_FUN_0042ec60(s_mesh_Load_____s__wrong_file_type_004ce110,param_2);
  }
  if (iStack_74 != 0xc) {
    thunk_FUN_0042ec60(s_mesh_Load_____s__wrong_file_vers_004ce0e0,param_2,iStack_74);
  }
  if (0x40 < uStack_6c) {
    thunk_FUN_0042ec60(s_mesh_Load_____s__too_many_object_004ce0b0,param_2,uStack_6c);
  }
  param_1[0x15] = iStack_5c;
  param_1[0x28] = uStack_70;
  param_1[0x14] = iStack_60;
  param_1[0x16] = iStack_58;
  piVar16 = aiStack_54;
  piVar15 = param_1 + 0x18;
  for (iVar12 = 10; iVar12 != 0; iVar12 = iVar12 + -1) {
    *piVar15 = *piVar16;
    piVar16 = piVar16 + 1;
    piVar15 = piVar15 + 1;
  }
  param_1[0xc] = iStack_64;
  iVar12 = thunk_FUN_0049a380(iStack_64 * 0x28,0x125,s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
  param_1[0xe] = iVar12;
  param_1[0xf] = uStack_6c;
  iVar12 = thunk_FUN_0049a380(uStack_6c * 0x60,0x127,s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
  param_1[0x10] = iVar12;
  iStack_9c = 0;
  iStack_a0 = 0;
  if (0 < param_1[0xf]) {
    iStack_98 = 0;
    do {
      piVar15 = (int *)(param_1[0x10] + iStack_98);
      thunk_FUN_0049a830(&iStack_2c,0x2c,iVar4,0x134,s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
      piVar15[0xb] = 0;
      piVar15[10] = iStack_4;
      *piVar15 = iStack_2c;
      piVar16 = aiStack_28;
      piVar15[1] = aiStack_28[0];
      piVar15 = piVar15 + 2;
      for (iVar11 = 8; piVar16 = piVar16 + 1, iVar11 != 0; iVar11 = iVar11 + -1) {
        *piVar15 = *piVar16;
        piVar15 = piVar15 + 1;
      }
      iVar11 = iStack_9c + iStack_2c;
      iStack_a0 = iStack_a0 + 1;
      iStack_98 = iStack_98 + 0x60;
      iStack_9c = iVar11;
    } while (iStack_a0 < param_1[0xf]);
  }
  iVar12 = thunk_FUN_0049a540(iVar11 << 4,0x141,s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
  param_1[4] = iVar12;
  iVar12 = thunk_FUN_0049a380(iVar11 << 5,0x142,s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
  param_1[6] = iVar12;
  iVar12 = thunk_FUN_0049a380(iVar11 << 4,0x144,s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
  param_1[9] = iVar12;
  puVar5 = (ushort *)
           thunk_FUN_0049a380(uStack_68 << 4,0x145,s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
  param_1[1] = uStack_68;
  param_1[7] = (int)puVar5;
  *param_1 = iVar11;
  puVar18 = puVar5;
  for (iVar12 = (uStack_68 & 0xfffffff) << 2; iVar12 != 0; iVar12 = iVar12 + -1) {
    puVar18[0] = 0;
    puVar18[1] = 0;
    puVar18 = puVar18 + 2;
  }
  bVar3 = true;
  for (iVar12 = 0; iVar12 != 0; iVar12 = iVar12 + -1) {
    *(undefined1 *)puVar18 = 0;
    puVar18 = (ushort *)((int)puVar18 + 1);
  }
  iVar12 = 0;
  if (0 < (int)uStack_68) {
    do {
      thunk_FUN_0049a830(&uStack_88,0x10,iVar4,0x155,s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
      *puVar5 = uStack_88;
      *(undefined1 *)(puVar5 + 1) = uStack_86;
      *(undefined1 *)((int)puVar5 + 3) = uStack_85;
      puVar5[2] = (ushort)uStack_84;
      *(undefined1 *)(puVar5 + 3) = uStack_84._2_1_;
      *(undefined1 *)((int)puVar5 + 7) = uStack_84._3_1_;
      puVar5[4] = uStack_80;
      *(undefined1 *)(puVar5 + 5) = uStack_7e;
      *(undefined1 *)((int)puVar5 + 0xb) = uStack_7d;
      puVar5[6] = (ushort)uStack_7c;
      *(char *)(puVar5 + 7) = uStack_7c._2_1_;
      if (((uStack_70 & 2) != 0) && (uStack_7c._2_1_ != '\0')) {
        bVar3 = false;
      }
      if (((iVar11 <= (int)(uint)*puVar5) || (iVar11 <= (int)(uint)puVar5[2])) ||
         (iVar11 <= (int)(uint)puVar5[4])) {
        thunk_FUN_0042ec60(s__s__face___i__vertex_id_out_of_r_004ce080,param_2,iVar12);
      }
      puVar5 = puVar5 + 8;
      iVar12 = iVar12 + 1;
    } while (iVar12 < (int)uStack_68);
  }
  iVar11 = 0;
  if (0 < param_1[0xf]) {
    iVar12 = 0;
    do {
      piVar16 = (int *)(param_1[0x10] + iVar12);
      iVar6 = piVar16[1] * *piVar16 * 0x10;
      if (0 < iVar6) {
        iVar6 = thunk_FUN_0049a8d0(iVar6,iVar4,0x170,s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
        piVar16[0xb] = iVar6;
      }
      iVar11 = iVar11 + 1;
      iVar12 = iVar12 + 0x60;
    } while (iVar11 < param_1[0xf]);
  }
  iVar11 = 0;
  iStack_a0 = 0;
  if (0 < param_1[0xc]) {
    do {
      thunk_FUN_0049a830(&iStack_2c,0x24,iVar4,0x18a,s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
      piVar16 = aiStack_28;
      piVar15 = (int *)(iVar11 + 4 + param_1[0xe]);
      for (iVar12 = 8; iVar12 != 0; iVar12 = iVar12 + -1) {
        *piVar15 = *piVar16;
        piVar16 = piVar16 + 1;
        piVar15 = piVar15 + 1;
      }
      *(int *)(iVar11 + param_1[0xe]) = iStack_2c;
      iStack_a0 = iStack_a0 + 1;
      iVar11 = iVar11 + 0x28;
    } while (iStack_a0 < param_1[0xc]);
  }
  iVar11 = 0;
  iVar12 = 0;
  if (0 < param_1[0xc]) {
    iVar6 = 0;
    do {
      *(int *)(iVar6 + 0x24 + param_1[0xe]) = iVar11;
      if (*(int *)(iVar6 + param_1[0xe]) == 0) {
        thunk_FUN_0042ec60(s__s__motion__i_has_no_frames__004ce05c,param_2,iVar12);
      }
      iVar11 = iVar11 + *(int *)(iVar6 + param_1[0xe]);
      iVar12 = iVar12 + 1;
      iVar6 = iVar6 + 0x28;
    } while (iVar12 < param_1[0xc]);
  }
  param_1[0xd] = iVar11;
  iVar12 = thunk_FUN_0049a8d0(param_1[0xf] * iVar11 * 0x14,iVar4,0x19f,
                              s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
  param_1[0x11] = iVar12;
  thunk_FUN_0040fb40(param_1,param_1[0xf] * iVar11);
  iVar12 = thunk_FUN_0049a8d0(iVar11 * 0xc,iVar4,0x1a4,s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
  param_1[0x13] = iVar12;
  iVar11 = thunk_FUN_0049a8d0(iVar11 * 0x28,iVar4,0x1a6,s_C__Tate_Tatuator_denis_asrc_anim_004ce158)
  ;
  param_1[0x22] = iVar11;
  iVar11 = thunk_FUN_0049a8d0(iStack_58 * 2,iVar4,0x1a8,s_C__Tate_Tatuator_denis_asrc_anim_004ce158)
  ;
  param_1[0x17] = iVar11;
  thunk_FUN_0049a830(&fStack_8c,4,iVar4,0x1aa,s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
  if (fStack_8c != 1.3224104e+22) {
    thunk_FUN_0042ec60(s___s____level___s__end_magic_inva_004cdfb8,param_2,&DAT_0055a888,fStack_8c,
                       iVar4,*(undefined4 *)(iVar4 + 0x54),*(undefined4 *)(iVar4 + 0x58),
                       *(undefined4 *)(iVar4 + 0x5c),*(undefined4 *)(iVar4 + 0x60),
                       *(undefined4 *)(iVar4 + 100),*(undefined4 *)(iVar4 + 0x68));
    thunk_FUN_0042ec60(s___s____level___s__end_magic_inva_004cdf84,param_2,&DAT_0055a888,fStack_8c);
  }
  if ((((byte)uStack_70 & 2) == 0) || (bVar3)) {
    pcVar21 = (char *)param_1[0x17];
    iVar11 = param_1[0x15] + param_1[0x14];
    if (0 < iVar11) {
      do {
        uVar14 = (int)*pcVar21 >> 0x1f;
        pcVar21[1] = -1;
        iVar11 = iVar11 + -1;
        pcVar21 = pcVar21 + (((int)*pcVar21 ^ uVar14) - uVar14) * 4 + 2;
      } while (iVar11 != 0);
    }
    iVar11 = 0;
    if (0 < param_1[1]) {
      iVar12 = 0;
      do {
        iVar11 = iVar11 + 1;
        *(undefined1 *)(param_1[7] + 0xe + iVar12) = 0xff;
        iVar12 = iVar12 + 0x10;
      } while (iVar11 < param_1[1]);
    }
  }
  iVar11 = param_1[1];
  iStack_94 = 0;
  if (0 < iVar11) {
    iStack_9c = 0;
    iVar12 = iVar11 << 4;
    do {
      iVar6 = param_1[7];
      puVar8 = (undefined4 *)(iVar6 + iStack_9c);
      if ((*(byte *)(iVar6 + 0xc + iStack_9c) & 2) == 0) {
        iStack_94 = iStack_94 + 1;
        iStack_9c = iStack_9c + 0x10;
      }
      else {
        iVar12 = iVar12 + -0x10;
        iVar11 = iVar11 + -1;
        puVar7 = (undefined4 *)(iVar6 + iVar12);
        uVar20 = *puVar7;
        uStack_84 = puVar7[1];
        uVar1 = puVar7[2];
        uStack_7c = puVar7[3];
        *puVar7 = *puVar8;
        puVar7[1] = puVar8[1];
        puVar7[2] = puVar8[2];
        puVar7[3] = puVar8[3];
        puVar8 = (undefined4 *)(param_1[7] + iStack_9c);
        *puVar8 = uVar20;
        puVar8[1] = uStack_84;
        puVar8[2] = uVar1;
        puVar8[3] = uStack_7c;
      }
    } while (iStack_94 < iVar11);
  }
  iVar12 = param_1[1];
  param_1[2] = iVar11;
  iVar6 = 0;
  param_1[3] = iVar12 - iVar11;
  param_1[0x2b] = 0;
  if (0 < iVar12) {
    pcVar21 = (char *)(param_1[7] + 0xe);
    do {
      if (*pcVar21 != -1) {
        param_1[0x2b] = param_1[0x2b] + 1;
      }
      pcVar21 = pcVar21 + 0x10;
      iVar12 = iVar12 + -1;
    } while (iVar12 != 0);
  }
  iVar11 = param_1[4];
  iStack_a0 = 0;
  if (0 < param_1[0xf]) {
    iStack_98 = 0;
    do {
      iVar12 = *(int *)(param_1[0x10] + iStack_98);
      if (0 < iVar12) {
        iVar9 = iVar6 * 0x10;
        iVar13 = 0;
        iVar6 = iVar6 + iVar12;
        puVar8 = (undefined4 *)(iVar9 + iVar11);
        do {
          puVar7 = (undefined4 *)(*(int *)(param_1[0x10] + 0x2c + iStack_98) + iVar13);
          iVar13 = iVar13 + 0x10;
          iVar12 = iVar12 + -1;
          *puVar8 = *puVar7;
          puVar8[1] = puVar7[1];
          puVar8[2] = puVar7[2];
          puVar8[3] = puVar7[3];
          puVar8 = puVar8 + 4;
        } while (iVar12 != 0);
      }
      iStack_a0 = iStack_a0 + 1;
      iStack_98 = iStack_98 + 0x60;
    } while (iStack_a0 < param_1[0xf]);
  }
  thunk_FUN_0049aa80(iVar4,0x200,s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
  if (DAT_00522958 == 0) {
    DAT_00522958 = 1;
    iStack_a0 = 0;
    pfVar17 = (float *)&DAT_00522154;
    do {
      fVar2 = (float)iStack_a0;
      pfVar10 = pfVar17 + 1;
      iStack_a0 = iStack_a0 + 1;
      *pfVar17 = fVar2 * _DAT_004c73a4;
      pfVar17 = pfVar10;
    } while ((int)pfVar10 < 0x522954);
    iStack_a0 = -0x100;
    pfVar17 = (float *)&DAT_00521954;
    do {
      fStack_8c = (float)iStack_a0 * (float)_DAT_004c7398;
      fVar19 = (float10)FUN_004b3070();
      fVar19 = ABS(fVar19 * (float10)_DAT_004c7388) + (float10)_DAT_004c7140;
      if (fVar19 <= (float10)_DAT_004c7378) {
        if (fVar19 < (float10)_DAT_004c7140) {
          fVar19 = (float10)_DAT_004c736c;
        }
      }
      else {
        fVar19 = (float10)_DAT_004c7370;
      }
      *pfVar17 = (float)fVar19;
      pfVar17 = pfVar17 + 1;
      iStack_a0 = iStack_a0 + 1;
    } while ((int)pfVar17 < 0x522154);
  }
  return;
}


