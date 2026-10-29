// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401159

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int thunk_FUN_00494050(char *param_1)

{
  char cVar1;
  int iVar2;
  uint *puVar3;
  undefined4 uVar4;
  undefined1 *puVar5;
  uint uVar6;
  uint uVar7;
  undefined1 *puVar8;
  int *piVar9;
  uint *puVar10;
  float *pfVar11;
  int iVar12;
  char *pcVar13;
  char *pcVar14;
  uint *puVar15;
  short *psVar16;
  int iStack_21c;
  undefined1 auStack_208 [4];
  undefined1 auStack_204 [4];
  undefined1 auStack_200 [512];
  
  uVar6 = 0xffffffff;
  pcVar13 = param_1;
  do {
    if (uVar6 == 0) break;
    uVar6 = uVar6 - 1;
    cVar1 = *pcVar13;
    pcVar13 = pcVar13 + 1;
  } while (cVar1 != '\0');
  if (0x1f < ~uVar6 - 1) {
    thunk_FUN_0042ec60();
  }
  iVar12 = 0;
  if (0 < DAT_005b4580) {
    piVar9 = &DAT_005b4554;
    do {
      iVar2 = __strcmpi((char *)(*piVar9 + 0x8164),param_1);
      if (iVar2 == 0) {
        return iVar12;
      }
      iVar12 = iVar12 + 1;
      piVar9 = piVar9 + 1;
    } while (iVar12 < DAT_005b4580);
  }
  FUN_004b364e(auStack_200,s_world_textures_8bit__s_pt_004de794,param_1);
  puVar3 = (uint *)thunk_FUN_0049a380(0x8184,0x4e,s_C__Tate_Tatuator_denis_jsrc_proc_004de740);
  uVar6 = 0xffffffff;
  (&DAT_005b4554)[DAT_005b4580] = puVar3;
  pcVar13 = param_1;
  do {
    pcVar14 = pcVar13;
    if (uVar6 == 0) break;
    uVar6 = uVar6 - 1;
    pcVar14 = pcVar13 + 1;
    cVar1 = *pcVar13;
    pcVar13 = pcVar14;
  } while (cVar1 != '\0');
  uVar6 = ~uVar6;
  puVar10 = (uint *)(pcVar14 + -uVar6);
  puVar15 = puVar3 + 0x2059;
  for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
    *puVar15 = *puVar10;
    puVar10 = puVar10 + 1;
    puVar15 = puVar15 + 1;
  }
  for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
    *(char *)puVar15 = (char)*puVar10;
    puVar10 = (uint *)((int)puVar10 + 1);
    puVar15 = (uint *)((int)puVar15 + 1);
  }
  uVar4 = thunk_FUN_0049ac00(auStack_200,1,0x52,s_C__Tate_Tatuator_denis_jsrc_proc_004de740);
  thunk_FUN_0049a830(puVar3,0x2750,uVar4,0x55,s_C__Tate_Tatuator_denis_jsrc_proc_004de740);
  thunk_FUN_0049aa80(uVar4,0x56,s_C__Tate_Tatuator_denis_jsrc_proc_004de740);
  *(ushort *)(puVar3 + 0x913) =
       (ushort)*(byte *)((int)puVar3 + 0x205e) * 0x100 + (ushort)*(byte *)((int)puVar3 + 0x205d);
  if (puVar3[0x813] == 1) {
    FUN_004b364e(auStack_200,s_world_textures_8bit__s_bmp_004de774,param_1);
    thunk_FUN_004524a0(puVar3 + 0x2057,puVar3 + 0x2058,auStack_208,auStack_204,auStack_200);
  }
  iVar12 = 0;
  if (0 < (int)puVar3[1]) {
    pfVar11 = (float *)(puVar3 + 0xc56);
    psVar16 = (short *)((int)puVar3 + 0x3e);
    do {
      pfVar11[-1] = (float)(int)psVar16[-1];
      *pfVar11 = (float)(int)*psVar16;
      iVar2 = FUN_004b5335();
      pfVar11[1] = (float)((float10)(int)puVar3[0xc] * (float10)_DAT_004c7dc0 +
                          ((float10)_DAT_004c7190 - (float10)(uint)(iVar2 % 0x32)) *
                          (float10)_DAT_004c7818 * (float10)(int)puVar3[0xc]);
      iVar2 = FUN_004b5335();
      iVar12 = iVar12 + 1;
      pfVar11[2] = (float)((float10)(int)puVar3[0xd] * (float10)_DAT_004c7dc0 +
                          ((float10)_DAT_004c7190 - (float10)(uint)(iVar2 % 0x32)) *
                          (float10)_DAT_004c7818 * (float10)(int)puVar3[0xd]);
      *(undefined1 *)((int)pfVar11 + 0xd) = *(undefined1 *)((int)psVar16 + 3);
      *(short *)((int)pfVar11 + 0xe) = psVar16[2];
      *(char *)(pfVar11 + 3) = (char)psVar16[1];
      pfVar11 = pfVar11 + 5;
      psVar16 = psVar16 + 4;
    } while (iVar12 < (int)puVar3[1]);
  }
  uVar6 = *puVar3 & 0x800000ff;
  if ((int)uVar6 < 0) {
    uVar6 = (uVar6 - 1 | 0xffffff00) + 1;
  }
  *puVar3 = uVar6;
  uVar6 = thunk_FUN_0049a540(puVar3[0x80f] * puVar3[0x810],0x32,
                             s_C__Tate_Tatuator_denis_jsrc_proc_004de740);
  puVar3[0x812] = uVar6;
  iStack_21c = 0;
  do {
    FUN_004b49eb((double)iStack_21c / (_DAT_004c7da0 - (double)(int)*puVar3 * _DAT_004c7db0) +
                 _DAT_004c7108);
    iVar12 = __ftol();
    if (0xff < iVar12) {
      iVar12 = 0xff;
    }
    iVar12 = iVar12 - puVar3[0xb];
    if (iVar12 < 0) {
      iVar12 = 0;
    }
    *(char *)(iStack_21c + 0x2d54 + (int)puVar3) = (char)iVar12;
    iStack_21c = iStack_21c + 1;
  } while (iStack_21c < 0x400);
  puVar3[0xe] = (uint)(puVar3[0xe] == 0);
  puVar5 = (undefined1 *)((int)puVar3 + 0x2951);
  iVar12 = 0x100;
  puVar8 = (undefined1 *)((int)puVar3 + 0x2451);
  do {
    puVar5[1] = puVar8[-1];
    *puVar5 = *puVar8;
    puVar5[-1] = puVar8[1];
    puVar5[2] = 0xff;
    puVar5 = puVar5 + 4;
    iVar12 = iVar12 + -1;
    puVar8 = puVar8 + 3;
  } while (iVar12 != 0);
  iVar12 = 8;
  do {
    if (puVar3[0x813] == 1) {
      thunk_FUN_004946d0();
    }
    else {
      thunk_FUN_00494980();
    }
    iVar12 = iVar12 + -1;
    puVar3[0x2055] = 0;
  } while (iVar12 != 0);
  uVar6 = (*DAT_005ccdb4)(puVar3[0x80f],puVar3[0x810],puVar3[0x812],puVar3 + 0xa54,0,1);
  puVar3[0xb54] = uVar6;
  puVar3[0x2056] = 1;
  iVar12 = DAT_005b4580;
  DAT_005b4580 = DAT_005b4580 + 1;
  return iVar12;
}


