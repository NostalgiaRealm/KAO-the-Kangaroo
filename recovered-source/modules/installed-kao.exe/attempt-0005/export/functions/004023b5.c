/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004023b5 thunk_FUN_004594f0
 * Signature and identifiers may be inferred. Body: 004023b5-004023b9
 * Decompiler message: 
 */

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void thunk_FUN_004594f0(float param_1,int param_2)

{
  char *pcVar1;
  int *piVar2;
  char cVar3;
  undefined *puVar4;
  float fVar5;
  float fVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  undefined1 *puVar10;
  char *pcVar11;
  int iVar12;
  uint uVar13;
  int iVar14;
  int *piVar15;
  uint uVar16;
  float fStack_182c;
  int iStack_1820;
  undefined4 uStack_181c;
  int iStack_1818;
  float fStack_1810;
  char cStack_1800;
  char acStack_17ff [1023];
  undefined1 auStack_1400 [1024];
  undefined1 auStack_1000 [1024];
  undefined1 auStack_c00 [1024];
  undefined1 auStack_800 [1024];
  undefined1 auStack_400 [1020];
  undefined4 uStack_4;
  
  uStack_4 = 0x4594fa;
  iVar7 = __strcmpi((char *)&DAT_0055a1dc,&DAT_004d5ff4);
  iVar12 = (-(uint)(iVar7 == 0) & 0xffffffe2) + 0x28;
  iVar7 = (-(uint)(iVar7 == 0) & 0x28) + 0x1c2;
  iVar8 = 0;
  if (*(int *)(DAT_0055ac40 + 0xc) != 10) {
    iVar14 = DAT_0055ac40 + 8;
    do {
      thunk_FUN_00451800(&cStack_1800,*(undefined4 *)(iVar14 + -8),&DAT_004d2e18);
      pcVar11 = &cStack_1800;
      cVar3 = cStack_1800;
      while (cVar3 != '\0') {
        pcVar1 = pcVar11 + 1;
        pcVar11 = pcVar11 + 1;
        cVar3 = *pcVar1;
      }
      iVar8 = __ftol();
      piVar15 = (int *)(iVar14 + 0x38);
      iVar14 = iVar14 + 0x34;
    } while (*piVar15 != 10);
  }
  iStack_1818 = ((-(uint)(DAT_004d5d94 != 0) & 0x5a) + 0xf0) - iVar8 / 2;
  iStack_1820 = 0;
  if (*(int *)(DAT_0055ac40 + 0xc) != 10) {
    piVar15 = (int *)(DAT_0055ac40 + 0x14);
    do {
      if (iStack_1820 == DAT_0055ac3c) {
        if (piVar15[-2] == 2) {
          fStack_182c = 1.4;
        }
        else {
          fStack_182c = 1.1;
        }
        fStack_182c = (float)piVar15[-4] * fStack_182c;
        uVar13 = param_2 << 0x18 | 0xffc8b4;
      }
      else {
        fStack_182c = (float)piVar15[-4];
        uVar13 = param_2 << 0x18 | 0xb4b4b4;
      }
      iVar8 = piVar15[-2];
      fVar5 = (float)((-(uint)(DAT_004d5d94 != 0) & 0x5a) + 0xf0);
      fVar5 = (((float)iStack_1818 - (fStack_182c - 1.0) * 24.0) - fVar5) * param_1 + fVar5;
      if (((iVar8 == 2) && (DAT_0055ac58 != 0)) && (iStack_1820 == DAT_0055ac3c)) {
        uVar16 = param_2 << 0x18 | 0xff0000;
      }
      else {
        uVar16 = uVar13;
        if (((int *)piVar15[4] != (int *)0x0) && (*(int *)piVar15[4] != 0)) {
          uVar16 = param_2 << 0x18 | 0x787878;
        }
      }
      if (iVar8 == 2) {
        iVar8 = *piVar15;
        if ((iVar8 < 0) || (0xd < iVar8)) {
          thunk_FUN_0042ec60(s_Bad_keydef__i_for_menu_item___s__004d5f68,iVar8,piVar15[-5]);
        }
        puVar4 = (&PTR_s_undef_004d3d20)[(&DAT_00628be0)[*piVar15]];
        thunk_FUN_00451800(auStack_c00,piVar15[-5],&DAT_004d2e18);
        uVar9 = __ftol();
        thunk_FUN_00457bf0(auStack_c00,0x28,uVar9,fStack_182c,fStack_182c * param_1,1,uVar13,1,0,0);
        thunk_FUN_00457bf0(puVar4,0x17c,uVar9,fStack_182c,fStack_182c * param_1,1,uVar16,1,0,0);
      }
      else if ((iVar8 == 4) || (iVar8 == 5)) {
        thunk_FUN_00451800(auStack_400,piVar15[-5],&DAT_004d2e18);
        uVar9 = __ftol(fStack_182c,fStack_182c * param_1,1,uVar16,1,0,0);
        thunk_FUN_00457bf0(auStack_400,iVar12,uVar9);
        if (piVar15[-2] == 4) {
          uStack_181c = DAT_0055ac2c;
          uVar9 = DAT_0055ac38;
        }
        else {
          uStack_181c = DAT_0055ab30;
          uVar9 = DAT_0055ac24;
        }
        fStack_1810 = *(float *)piVar15[5];
        if (0.0 <= fStack_1810) {
          if (1.0 < fStack_1810) {
            fStack_1810 = 1.0;
          }
        }
        else {
          fStack_1810 = 0.0;
        }
        (*DAT_005ccda8)(5,0);
        fVar6 = fStack_182c * param_1 * 48.0;
        thunk_FUN_00493ab0((float)iVar7,fVar5,param_1 * 100.0,fVar6,uVar16,uVar9,0,0,0x3f800000,
                           0x3f800000);
        thunk_FUN_00493ab0(fStack_1810 * 80.0 + (float)iVar7,fVar5,param_1 * 20.0,fVar6,uVar16,
                           uStack_181c,0,0,0x3f800000,0x3f800000);
        (*DAT_005ccda8)(5,2);
      }
      else if (iVar8 == 8) {
        thunk_FUN_00451800(auStack_1400,piVar15[-5],&DAT_004d2e18);
        uVar9 = __ftol();
        thunk_FUN_00457bf0(auStack_1400,iVar12,uVar9,fStack_182c,fStack_182c * param_1,1,uVar16,1,0,
                           0);
        pcVar11 = s__Stereo__004d5fe8;
        if (*(int *)piVar15[5] == 0) {
          pcVar11 = s__Mono__004d5fe0;
        }
        thunk_FUN_00451800(auStack_1400,pcVar11,&DAT_004d2e18);
        thunk_FUN_00457bf0(auStack_1400,iVar7,uVar9,fStack_182c,fStack_182c * param_1,1,uVar16,1,0,0
                          );
      }
      else if (iVar8 == 7) {
        thunk_FUN_00451800(auStack_1000,piVar15[-5],&DAT_004d2e18);
        uVar9 = __ftol();
        thunk_FUN_00457bf0(auStack_1000,iVar12,uVar9,fStack_182c,fStack_182c * param_1,1,uVar16,1,0,
                           0);
        if (((*(int *)piVar15[5] == 0) || (piVar15[1] == 0)) ||
           (((int *)piVar15[4] != (int *)0x0 && (*(int *)piVar15[4] != 0)))) {
          pcVar11 = s__Off__004d5fd0;
        }
        else {
          pcVar11 = &DAT_004d5fd8;
        }
        thunk_FUN_00451800(auStack_1000,pcVar11,&DAT_004d2e18);
        thunk_FUN_00457bf0(auStack_1000,iVar7,uVar9,fStack_182c,fStack_182c * param_1,1,uVar16,1,0,0
                          );
      }
      else if (iVar8 == 3) {
        iVar8 = *piVar15;
        if ((iVar8 < 0) || (9 < iVar8)) {
          thunk_FUN_0042ec60(s_GetSaveGameId____Bad_save_game_i_004d5fa0,iVar8);
        }
        iVar8 = *piVar15;
        thunk_FUN_00451800(auStack_800,piVar15[-5],&DAT_004d2e18);
        if ((&DAT_00644f78)[iVar8 * 0x11] == 0) {
          puVar10 = &DAT_00644f7c + iVar8 * 0x44;
        }
        else {
          puVar10 = (undefined1 *)
                    thunk_FUN_00451800(auStack_800,s__EmptySlot__004d5f90,&DAT_004d2e18);
        }
        uVar9 = __ftol(fStack_182c,fStack_182c * param_1,0,uVar16,0,0,0);
        thunk_FUN_00457bf0(puVar10,0x140,uVar9);
      }
      else {
        thunk_FUN_00451800(&cStack_1800,piVar15[-5],&DAT_004d2e18);
        uVar9 = __ftol(fStack_182c,fStack_182c * param_1,0,uVar16,1,0,0);
        thunk_FUN_00457bf0(&cStack_1800,0x140,uVar9);
      }
      pcVar11 = &cStack_1800;
      cVar3 = cStack_1800;
      while (cVar3 != '\0') {
        pcVar1 = pcVar11 + 1;
        pcVar11 = pcVar11 + 1;
        cVar3 = *pcVar1;
      }
      iStack_1818 = __ftol();
      iStack_1820 = iStack_1820 + 1;
      piVar2 = piVar15 + 0xb;
      piVar15 = piVar15 + 0xd;
    } while (*piVar2 != 10);
  }
  return;
}

