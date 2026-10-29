// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401866

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004a64e0(short *param_1,undefined4 *param_2,int param_3,undefined4 *param_4,
                       undefined4 *param_5)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  short *psVar5;
  undefined4 uVar6;
  int iVar7;
  short sVar8;
  int iVar9;
  int *piVar10;
  uint uVar11;
  int *piVar12;
  int aiStack_2c [5];
  short sStack_16;
  undefined4 uStack_a;
  
  uVar1 = thunk_FUN_0049ac00(param_1,1,0x20,s_C__Tate_Tatuator_denis_jsrc_wave_004dfb24);
  uVar2 = thunk_FUN_0049b0f0(uVar1,0x21,s_C__Tate_Tatuator_denis_jsrc_wave_004dfb24);
  if (_DAT_004c7f04 < (float)uVar2) {
    thunk_FUN_0042ec60(s_Wave_file__s_too_large___004dfb04,param_1);
  }
  iVar3 = __ftol();
  piVar4 = (int *)thunk_FUN_0049a380(iVar3,0x25,s_C__Tate_Tatuator_denis_jsrc_wave_004dfb24);
  thunk_FUN_0049a830(piVar4,iVar3,uVar1,0x26,s_C__Tate_Tatuator_denis_jsrc_wave_004dfb24);
  piVar10 = piVar4;
  piVar12 = aiStack_2c;
  for (iVar9 = 0xb; iVar9 != 0; iVar9 = iVar9 + -1) {
    *piVar12 = *piVar10;
    piVar10 = piVar10 + 1;
    piVar12 = piVar12 + 1;
  }
  if ((aiStack_2c[0] != DAT_004dfafc) || (aiStack_2c[2] != DAT_004dfaf4)) {
    thunk_FUN_0042ec60(s_Not_valid_wave_format_in_file__s_004dfacc,param_1);
  }
  if (sStack_16 != 1) {
    thunk_FUN_0042ec60(s_Only_mono_sample_are_supported___004dfa98,param_1);
  }
  iVar3 = iVar3 + -4;
  iVar9 = 0;
  if (-1 < iVar3) {
    do {
      if (*(int *)(iVar9 + (int)piVar4) == DAT_004dfa90) {
        if (iVar9 + (int)piVar4 != 0) {
          *param_5 = 0;
          *param_4 = 0;
          iVar9 = 0;
          if (iVar3 < 0) goto LAB_004a666a;
          goto LAB_004a663b;
        }
        break;
      }
      iVar9 = iVar9 + 1;
    } while (iVar9 <= iVar3);
  }
  thunk_FUN_0042ec60(s_Not_valid_wave_format_in_file__s_004dfa50,param_1);
  FUN_004b5353(piVar4);
  thunk_FUN_0049aa80(uVar1,0x35,s_C__Tate_Tatuator_denis_jsrc_wave_004dfb24);
  return;
  while (iVar9 = iVar9 + 1, iVar9 <= iVar3) {
LAB_004a663b:
    if (*(int *)(iVar9 + (int)piVar4) == DAT_004d5930) {
      iVar9 = iVar9 + (int)piVar4;
      if ((iVar9 != 0) && (*(int *)(iVar9 + 4) == 0x3c)) {
        *param_4 = *(undefined4 *)(iVar9 + 0x34);
        *param_5 = *(undefined4 *)(iVar9 + 0x38);
      }
      break;
    }
  }
LAB_004a666a:
  uVar2 = __ftol();
  psVar5 = (short *)thunk_FUN_0049a380(uVar2,0x45,s_C__Tate_Tatuator_denis_jsrc_wave_004dfb24);
  *param_2 = psVar5;
  iVar9 = 0;
  uVar11 = uVar2 >> ((byte)(*(ushort *)(param_3 + 0x22) >> 4) & 0x1f);
  if (-1 < iVar3) {
    do {
      if (*(int *)(iVar9 + (int)piVar4) == DAT_004dfa90) {
        iVar9 = iVar9 + (int)piVar4;
        goto LAB_004a6714;
      }
      iVar9 = iVar9 + 1;
    } while (iVar9 <= iVar3);
  }
  iVar9 = 0;
LAB_004a6714:
  uVar6 = __ftol();
  *param_4 = uVar6;
  uVar6 = __ftol();
  *param_5 = uVar6;
  iVar3 = 0;
  param_1 = psVar5;
  if (0 < (int)uVar11) {
    do {
      iVar7 = __ftol();
      if ((short)uStack_a == 8) {
        sVar8 = (ushort)*(byte *)(iVar7 + iVar9 + 8) << 8;
      }
      else {
        sVar8 = -0x8000 - *(short *)(iVar9 + 8 + iVar7 * 2);
      }
      if (*(short *)(param_3 + 0x22) == 8) {
        *(char *)(iVar3 + (int)psVar5) = (char)((int)sVar8 + ((int)sVar8 >> 0x1f & 0xffU) >> 8);
      }
      else if ((short)uStack_a == 8) {
        *param_1 = sVar8 + -0x8000;
      }
      else {
        *param_1 = -0x8000 - sVar8;
      }
      iVar3 = iVar3 + 1;
      param_1 = param_1 + 1;
    } while (iVar3 < (int)uVar11);
  }
  *(uint *)(param_3 + 0x28) = uVar2;
  thunk_FUN_0049aa80(uVar1,99,s_C__Tate_Tatuator_denis_jsrc_wave_004dfb24);
  thunk_FUN_0049a740(piVar4,100,s_C__Tate_Tatuator_denis_jsrc_wave_004dfb24);
  return;
}


