// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402e2d

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0041cb10(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  float10 fVar5;
  undefined4 auStack_e4 [19];
  undefined4 uStack_98;
  char *pcStack_94;
  undefined4 uStack_90;
  undefined4 uStack_8c;
  undefined4 uStack_88;
  int iStack_84;
  undefined4 uStack_80;
  char *pcStack_7c;
  undefined4 auStack_68 [13];
  undefined4 uStack_34;
  
  if (*(char *)(param_1 + 0x60) == 'H') {
    return;
  }
  if (*(char *)(param_1 + 0x60) == '\b') {
    return;
  }
  pcStack_7c = (char *)0x461c4000;
  uStack_80 = 0x41cb38;
  fVar5 = (float10)thunk_FUN_00474d60();
  if (fVar5 < (float10)_DAT_004c71dc) {
    pcStack_7c = (char *)0x40400000;
    uStack_80 = 0x41cb54;
    thunk_FUN_00474d60();
    pcStack_7c = (char *)0x41cb5c;
    uVar1 = __ftol();
    switch(uVar1) {
    case 0:
      pcStack_94 = s_charact_b4_r1_004cf420;
      break;
    case 1:
      pcStack_94 = s_charact_b4_r2_004cf410;
      break;
    case 2:
      pcStack_94 = s_charact_b4_r3_004cf400;
      break;
    case 3:
      pcStack_94 = s_charact_b4_r4_004cf3f0;
      break;
    default:
      goto switchD_0041cb61_default;
    }
    pcStack_7c = (char *)0x0;
    uStack_80 = 0;
    iStack_84 = 0;
    uStack_88 = 0;
    uStack_8c = 0;
    uStack_90 = 1;
    uStack_98 = 0x41cba3;
    uStack_90 = thunk_FUN_0049e5c0();
    pcStack_94 = (char *)0x41cbac;
    thunk_FUN_0049e620();
  }
switchD_0041cb61_default:
  if (*(char *)(param_1 + 0x60) != '#') {
    DAT_005238ac = 0;
    if (*(char *)(param_1 + 0x60) == '\"') {
      _DAT_004cf1a4 = _DAT_004cf1a4 - _DAT_005238a4;
      DAT_005238a0 = 1;
      if (_DAT_004cf1a4 <= _DAT_004c7480) {
        _DAT_004cf1a4 = 0.0;
      }
    }
    else if (DAT_005238a0 == 0) {
      _DAT_004cf1a4 = _DAT_004cf1a4 + _DAT_004c707c;
      if ((_DAT_004cf1a4 == _DAT_004c7498) && (DAT_004cf1a8 == 0)) {
        pcStack_7c = s_button_004cf3e8;
        uStack_80 = 0x41cc07;
        iVar2 = thunk_FUN_00440250();
        if (iVar2 == -1) {
          pcStack_7c = s_Ty_pizdo__dla_ufoka_ma_byc_zdefi_004cf370;
          uStack_80 = 0x41cc1b;
          thunk_FUN_0042ec60();
        }
        pcStack_7c = (char *)0x28;
        uStack_80 = 0;
        uStack_88 = 0x41cc27;
        iStack_84 = iVar2;
        thunk_FUN_0043da20();
        DAT_004cf1a8 = 1;
      }
      if ((_DAT_004c7494 <= _DAT_004cf1a4) && (DAT_004cf1ac == 0)) {
        pcStack_7c = s_zone_term_004cf364;
        uStack_80 = 0x41cc61;
        iVar2 = thunk_FUN_004403d0();
        if (iVar2 == -1) {
          pcStack_7c = s_brak_strefy_zone_term___004cf348;
          uStack_80 = 0x41cc75;
          thunk_FUN_0042ec60();
        }
        pcStack_7c = (char *)0x1;
        uStack_80 = 1;
        uStack_88 = 0x41cc82;
        iStack_84 = iVar2;
        thunk_FUN_0043e5b0();
        DAT_004cf1ac = 1;
      }
    }
    else {
      _DAT_004cf1a4 = _DAT_004cf1a4 - (float)DAT_004cf1b8 * (float)_DAT_004c7488;
    }
    pcStack_7c = s_boss_elect1_004cf268;
    uStack_80 = 0x41ccea;
    iVar2 = thunk_FUN_00492070();
    if (iVar2 == 0) {
      if (*(char *)(param_1 + 0x60) != '\"') {
        iStack_84 = *(int *)(param_1 + 0x250);
        *(undefined1 *)(param_1 + 0x60) = 0x22;
        if (iStack_84 != -1) {
          pcStack_7c = (char *)0x0;
          uStack_80 = 1;
          uStack_88 = 0x41cd81;
          thunk_FUN_00479300();
        }
        uStack_80 = *(undefined4 *)(param_1 + 0x24c);
        pcStack_7c = (char *)auStack_68;
        *(undefined4 *)(param_1 + 0x250) = 0xffffffff;
        iStack_84 = 0x41cd9f;
        thunk_FUN_00477220();
        pcStack_7c = (char *)0x0;
        puVar3 = auStack_68;
        puVar4 = auStack_e4;
        for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
          *puVar4 = *puVar3;
          puVar3 = puVar3 + 1;
          puVar4 = puVar4 + 1;
        }
        thunk_FUN_00477190(*(undefined4 *)(param_1 + 0x24c));
        _DAT_005238a4 = ((_DAT_004cf1a4 - _DAT_004c7480) + _DAT_004c707c) * _DAT_004c747c;
        if (_DAT_005238a4 < (float)_DAT_004c7070) {
          _DAT_005238a4 = 1.0;
        }
        DAT_004cf1a8 = 0;
        DAT_004cf1ac = 0;
      }
    }
    else {
      if (*(char *)(param_1 + 0x60) == '\"') {
        pcStack_7c = (char *)0x0;
        DAT_005238a0 = 0;
        _DAT_004cf1a4 = 160.0;
        uVar1 = *(undefined4 *)(param_1 + 0x24c);
        uStack_34 = 0xa0;
        puVar3 = auStack_68;
        puVar4 = auStack_e4;
        for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
          *puVar4 = *puVar3;
          puVar3 = puVar3 + 1;
          puVar4 = puVar4 + 1;
        }
        thunk_FUN_00477190(uVar1);
        *(undefined1 *)(param_1 + 0x60) = 1;
        *(undefined4 *)(param_1 + 600) = 0xffffffff;
        *(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(param_1 + 0x84);
        *(undefined4 *)(param_1 + 0x228) = 0;
        *(undefined4 *)(param_1 + 0x34) = 0;
      }
      pcStack_7c = (char *)param_1;
      uStack_80 = 0x41cd59;
      thunk_FUN_0041c930();
    }
    pcStack_7c = (char *)param_1;
    uStack_80 = 0x41ce09;
    thunk_FUN_0041c4e0();
    if ((DAT_004daad0 < 1) && (*(char *)(param_1 + 0x60) == '\x02')) {
      *(undefined1 *)(param_1 + 0x60) = 1;
      *(undefined4 *)(param_1 + 600) = 0xffffffff;
      *(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(param_1 + 0x84);
      *(undefined4 *)(param_1 + 0x228) = 0;
      *(undefined4 *)(param_1 + 0x34) = 0;
    }
  }
  return;
}


