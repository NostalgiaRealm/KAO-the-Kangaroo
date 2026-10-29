// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402c4d

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0046a7b0(void)

{
  byte bVar1;
  bool bVar2;
  float fVar3;
  ushort uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  bool bVar10;
  bool bVar11;
  float fStack_a8;
  float fStack_a4;
  float fStack_a0;
  float fStack_9c;
  undefined4 uStack_98;
  float fStack_94;
  float fStack_90;
  float fStack_8c;
  uint uStack_88;
  undefined1 auStack_84 [12];
  float fStack_78;
  float fStack_74;
  float fStack_70;
  undefined4 uStack_50;
  undefined4 uStack_3c;
  undefined1 auStack_1c [28];
  
  if (DAT_0055b07c == 0) {
    return;
  }
  bVar2 = true;
  if (((DAT_00565a6c == 0) && (DAT_005661c0 != 1)) && (DAT_005661c0 != 2)) {
    DAT_005669e4 = DAT_0055a0d8;
  }
  else {
    DAT_005669e4 = 0;
  }
  if ((DAT_00557d44 != 0) && (DAT_00557d3c == 0)) {
    fStack_78 = DAT_00578d24;
    fStack_74 = DAT_00578d28;
    fStack_70 = DAT_00578d2c;
    uStack_3c = 1;
    uStack_50 = 0x1f;
    thunk_FUN_004764e0(0xd,auStack_84,0,1);
  }
  if ((DAT_00578d10 != -999999) && (DAT_00578d10 != -0xf423e)) {
    if ((DAT_00578d10 < 1) || (0 < DAT_004daad0)) {
      DAT_00578d10 = DAT_004daad0;
    }
    else {
      fStack_a8 = DAT_00578d24;
      fStack_a4 = DAT_00578d28;
      fStack_a0 = DAT_00578d2c;
      iVar5 = thunk_FUN_00444d60(&fStack_a8,auStack_1c,1,0);
      if (iVar5 == 0) {
        DAT_00566a08 = DAT_00578d24;
        DAT_00566a0c = DAT_00578d28;
        DAT_00566a10 = DAT_00578d2c;
        DAT_00566a40 = DAT_00578d1c;
        DAT_00566a44 = DAT_00578d20;
        DAT_00578d10 = -999999;
      }
      else {
        DAT_00578d10 = -0xf423e;
      }
    }
  }
  if ((DAT_00565a2c != (uint *)0x0) && (DAT_00565a84 + DAT_0056621c * 4 <= (int)DAT_00557d3c)) {
    DAT_00565a2c = (uint *)0x0;
  }
  bVar10 = 3 < DAT_00566b40;
  if (bVar10) {
    DAT_00566b40 = 0;
  }
  if (DAT_004daad0 < 1) {
    DAT_00566998 = DAT_00566998 + 1;
  }
  else if (DAT_00566998 != 0) {
    DAT_00566998 = DAT_00566998 + -1;
  }
  if ((0 < DAT_004daad0) && (DAT_00578e14 == 0)) {
    if (DAT_005660ac == DAT_00566b68) {
      if (DAT_00578dbc == 0) {
        if ((DAT_00578dc0 == 0) &&
           (iVar5 = thunk_FUN_004a09f0(&uStack_88,&DAT_00578d24), iVar5 == 0)) {
          DAT_00566238 = thunk_FUN_0049e620(DAT_005669a4,&DAT_00578d24,0x44000000,0x44800000,
                                            &DAT_00578dbc,1);
          DAT_00578dc0 = 1;
        }
      }
      else {
        thunk_FUN_0049ea50(DAT_00566238,&DAT_00578d24,0x44000000,0x44800000,1);
      }
    }
    else {
      if (DAT_00578dbc != 0) {
        thunk_FUN_0049e950(DAT_00566238,1);
      }
      DAT_00578dc0 = 0;
    }
  }
  thunk_FUN_004671c0();
  fStack_94 = DAT_00578d24;
  uStack_88 = (uint)DAT_00578d1c._2_2_;
  fStack_90 = DAT_00578d28;
  fStack_8c = DAT_00578d2c;
  uVar4 = DAT_00578d1c._2_2_;
  if (DAT_00566c38 != 0) {
    DAT_00566c38 = 0;
    uVar4 = DAT_00565a92;
  }
  uVar4 = uVar4 + _DAT_005669f0;
  fStack_9c = (float)CONCAT22(fStack_9c._2_2_,uVar4);
  DAT_00578d1c = CONCAT22(uVar4,(undefined2)DAT_00578d1c);
  DAT_00578d24 = DAT_00578d24 -
                 ((float)(&DAT_00628c7c)[uVar4 >> 3] * _DAT_005661a4 +
                 (float)(&DAT_0062ac7c)[uVar4 >> 3] * _DAT_005661b4);
  DAT_00578d2c = DAT_00578d2c -
                 ((float)(&DAT_0062ac7c)[uVar4 >> 3] * _DAT_005661a4 -
                 (float)(&DAT_00628c7c)[uVar4 >> 3] * _DAT_005661b4);
  fVar3 = _DAT_0057e5a8 * _DAT_004c736c;
  fStack_a4 = _DAT_0057e5ac * _DAT_004c736c;
  fStack_a0 = _DAT_0057e5b0 * _DAT_004c736c;
  if ((float)_DAT_004c7140 < fVar3 * fVar3 + fStack_a4 * fStack_a4 + fStack_a0 * fStack_a0) {
    DAT_00578d24 = fVar3 + DAT_00578d24;
    DAT_00578d28 = DAT_00578d28 + fStack_a4;
    DAT_00578d2c = DAT_00578d2c + fStack_a0;
  }
  thunk_FUN_004644c0();
  if (((DAT_00565924 == 0) && (DAT_005660ac == DAT_00566240)) && (DAT_00566b70 != 0)) {
    DAT_00578d24 = _DAT_00578da4 + DAT_00578d24;
    DAT_00578d28 = _DAT_00578da8 + DAT_00578d28;
    DAT_00578d2c = _DAT_00578dac + DAT_00578d2c;
  }
  if (DAT_00578d7c == 0) {
    thunk_FUN_0045f4b0(bVar10);
  }
  thunk_FUN_004689f0();
  thunk_FUN_00468e00(bVar10);
  thunk_FUN_004603e0(DAT_0063573c,DAT_00635748 + DAT_00635738);
  thunk_FUN_004603e0(DAT_00635744,DAT_00635740);
  thunk_FUN_004603e0(DAT_00635754,DAT_00635750);
  DAT_00565d44 = thunk_FUN_00466de0(&fStack_94,1);
  if ((DAT_00565aac == (uint *)0x0) || (DAT_00565d44 != 0)) {
    if (DAT_00578db0 != 0) {
      thunk_FUN_0049e950(DAT_004daae0,1);
    }
  }
  else if (DAT_00566b70 == 0) {
    fStack_a8 = ((float)DAT_00565aac[1] + (float)DAT_00565aac[4]) * _DAT_004c714c;
    fStack_a4 = ((float)DAT_00565aac[2] + (float)DAT_00565aac[5]) * _DAT_004c714c;
    fStack_a0 = ((float)DAT_00565aac[3] + (float)DAT_00565aac[6]) * _DAT_004c714c;
    if (DAT_00578db0 == 0) {
      DAT_004daae0 = thunk_FUN_0049e620(DAT_00578db4,&fStack_a8,0x43800000,0x44800000,&DAT_00578db0,
                                        1);
    }
    else {
      thunk_FUN_0049ea50(DAT_004daae0,&fStack_a8,0x43800000,0x44800000);
    }
  }
  thunk_FUN_00469380();
  if ((DAT_00578de0 == 0) && ((*(byte *)((int)&DAT_00578c98 + DAT_005660ac) & 2) == 0)) {
    if (0 < DAT_004daad0) {
      thunk_FUN_0046a490();
      DAT_00578da0 = 0;
      if ((DAT_00565aac == (uint *)0x0) || (DAT_00565d44 != 0)) {
        bVar2 = false;
      }
      bVar11 = DAT_00565a2c != (uint *)0x0;
      if (bVar2) {
        *DAT_00565aac = *DAT_00565aac | 8;
      }
      if (bVar11) {
        *DAT_00565a2c = *DAT_00565a2c | 8;
      }
      DAT_00565fc8 = 0;
      DAT_00565948 = 0;
      DAT_00566a28 = thunk_FUN_00423820(&fStack_a8,0x41c80000,0x42c80000,0x42200000,0x41a00000,
                                        &DAT_00578d24,&fStack_94,9,&LAB_00401604);
      if (DAT_00566a28 == 0) {
        DAT_00565fc8 = 1;
        DAT_00566224 = DAT_00566224 + 1;
      }
      else {
        DAT_00566224 = 0;
      }
      if ((DAT_00578da0 != 0) || (DAT_00566a28 == 0)) {
        DAT_00566c5c = 0;
        _DAT_00565ac0 = 0;
        DAT_00565ac4 = 0;
        _DAT_00565ac8 = 0;
      }
      if (DAT_00566a28 == 0) {
        DAT_00578da0 = 1;
        DAT_00566898 = 0;
        DAT_00578d24 = fStack_94;
        DAT_00578d28 = fStack_90;
        DAT_00578d2c = fStack_8c;
      }
      else {
        DAT_00578d24 = fStack_a8 + DAT_00578d24;
        DAT_00578d28 = DAT_00578d28 + fStack_a4;
        DAT_00578d2c = DAT_00578d2c + fStack_a0;
      }
      if (bVar2) {
        *DAT_00565aac = *DAT_00565aac & 0xfffffff7;
      }
      if (bVar11) {
        *DAT_00565a2c = *DAT_00565a2c & 0xfffffff7;
      }
      if (DAT_00565948 != 0) {
        thunk_FUN_0045f320(DAT_00565948);
      }
      goto LAB_0046ae67;
    }
LAB_0046ae6f:
    DAT_004daad0 = 0;
    DAT_00565c64 = DAT_00565c64 + 1;
    if ((uint)(DAT_00578d74 * 4) < DAT_00565c64) {
      uVar6 = 0x8000;
    }
    else {
      uVar6 = (DAT_00565c64 * 0x8000) / (uint)(DAT_00578d74 * 4);
    }
    thunk_FUN_00429810(uVar6,1);
  }
  else {
LAB_0046ae67:
    if (DAT_004daad0 < 1) goto LAB_0046ae6f;
  }
  if (((*(byte *)((int)&DAT_00578c98 + DAT_005660ac) & 0x40) != 0) &&
     (1 < (int)(&DAT_00565d5c)[DAT_005660ac])) {
    DAT_00578d1c._2_2_ =
         DAT_00578d1c._2_2_ + (short)(0x8000 / (longlong)((&DAT_00565d5c)[DAT_005660ac] * 4 + -4));
  }
  if ((DAT_00578de0 != 0) && (DAT_00578df0 == 0)) {
    DAT_00578de4 = DAT_00578de4 + 1;
  }
  if (!bVar10) {
    FUN_0046ba60(DAT_00566b44);
    goto LAB_0046b538;
  }
  if (DAT_00565ab0 != 0) {
    DAT_00565ab0 = DAT_00565ab0 + -1;
  }
  DAT_005658e0 = (uint)(SQRT((_DAT_0056688c - DAT_00578d24) * (_DAT_0056688c - DAT_00578d24) +
                             (_DAT_00566890 - DAT_00578d28) * (_DAT_00566890 - DAT_00578d28) +
                             (_DAT_00566894 - DAT_00578d2c) * (_DAT_00566894 - DAT_00578d2c)) <
                       (float)_DAT_004c7070);
  _DAT_00566890 = DAT_00578d28;
  _DAT_0056688c = DAT_00578d24;
  _DAT_00566894 = DAT_00578d2c;
  if (DAT_00578d78 == 0) {
    if ((DAT_00578d7c == 2) || ((uint)((&DAT_00565d5c)[DAT_00565ffc] << 2) <= DAT_00565c64)) {
      DAT_00578d78 = 1;
      DAT_00578d68 = (DAT_00578d7c != 2) - 1 & DAT_00578d70;
      DAT_00578d38 = DAT_00578d24;
      DAT_00578d3c = DAT_00578d28;
      DAT_00578d40 = DAT_00578d2c;
      DAT_00578d30 = DAT_00578d1c;
      DAT_00578d34 = DAT_00578d20;
    }
  }
  else {
    DAT_00578d68 = DAT_00578d68 + 1;
  }
  if ((*(byte *)((int)&DAT_00578c98 + DAT_005660ac) & 4) == 0) {
    DAT_00566898 = 0;
  }
  else {
    DAT_00566898 = DAT_00566898 + 1;
  }
  thunk_FUN_00465cb0();
  thunk_FUN_004678f0();
  DAT_00566b44 = thunk_FUN_0045d6f0();
  if (((DAT_00566b44 & 0x66) == 0) && ((DAT_00566b44 & 0x800) == 0)) {
    DAT_00578d5c = DAT_00578d5c + 1;
  }
  else {
    DAT_00578d5c = 0;
  }
  uStack_98 = FUN_0046ba60(DAT_00566b44);
  if (DAT_00566bb4 == 0) {
    if (0 < DAT_00578d9c) {
      DAT_00578d9c = DAT_00578d9c + -1;
    }
  }
  else if (DAT_00578d9c < 0x10) {
    DAT_00578d9c = DAT_00578d9c + 2;
  }
  if (DAT_00565c70 == 0) {
    if (0 < DAT_00578d98) {
      DAT_00578d98 = DAT_00578d98 + -1;
    }
  }
  else if (DAT_00578d98 < 0x10) {
    DAT_00578d98 = DAT_00578d98 + 2;
  }
  if (((((DAT_00566a18 != 0) && (DAT_00578de0 == 0)) && (DAT_00557d38 == 0)) &&
      ((0 < DAT_00566b74 && (0 < DAT_004daad0)))) &&
     ((DAT_00566198 != 0 &&
      (((float)_DAT_004c77b0 <= DAT_0056608c && (DAT_00566bb0 <= DAT_00557d3c)))))) {
    uVar6 = 0;
    if (DAT_00635758 != 0) {
      iVar9 = 0;
      iVar5 = DAT_0063575c;
      do {
        if (((*(byte *)(iVar9 + 0x40 + iVar5) & 0x80) != 0) &&
           (iVar7 = thunk_FUN_004a61d0(&DAT_00578d24,iVar9 + 0x20 + iVar5,iVar9 + 0x2c + iVar5),
           iVar5 = DAT_0063575c, iVar7 != 0)) goto LAB_0046b18f;
        uVar6 = uVar6 + 1;
        iVar9 = iVar9 + 0x4c;
      } while (uVar6 < DAT_00635758);
    }
    iVar5 = FUN_004c0fb0(&DAT_0055a888,&DAT_004cf11c,4);
    if (iVar5 != 0) {
      DAT_00557d38 = 4;
      DAT_00566bb0 = DAT_00557d3c + 0x7d;
    }
  }
LAB_0046b18f:
  iVar5 = DAT_005661c0;
  if (DAT_00566bb4 == 0) {
    DAT_00565aac = (uint *)0x0;
  }
  if ((9 < DAT_00566c74) || ((float)_DAT_004c77b0 <= DAT_0056608c)) {
    DAT_00578dd8 = 0;
  }
  else {
    DAT_00578dd8 = DAT_00578dd8 + 1;
  }
  _DAT_005668a0 = DAT_005661c0;
  if (DAT_005661c0 == 0) {
    if ((DAT_00565914 == 5) && (DAT_00566198 != 0)) {
LAB_0046b1f8:
      DAT_005661c0 = 1;
    }
    else {
LAB_0046b259:
      if ((DAT_00578dd8 < 0x10) || ((DAT_005658e0 != 0 || (DAT_00566198 == 0)))) {
        DAT_005661c0 = 0;
        goto LAB_0046b2aa;
      }
      DAT_005661c0 = 3;
    }
    _DAT_004daaec = 0x40400000;
    _DAT_004daae8 = 0x3e99999a;
    DAT_004daaf0 = 0x3f800000;
    _DAT_004daaf4 = 0x3f800000;
    _DAT_004daaf8 = 0x3f800000;
    _DAT_004daafc = 0x3ca3d70a;
    DAT_00565910 = 10;
    DAT_00566b84 = DAT_00565fe0;
    if ((DAT_005661c0 == 1) && (DAT_00566b84 = DAT_00566b68, DAT_00566c7c != 0)) {
      DAT_00566b84 = DAT_00565aa4;
    }
  }
  else if ((DAT_005661c0 == 3) || (DAT_005661c0 == 1)) {
    if (DAT_00565914 != 5) goto LAB_0046b259;
    goto LAB_0046b1f8;
  }
LAB_0046b2aa:
  if (iVar5 == 0) {
    if (DAT_005661c0 == 1) {
      if (DAT_004daae4 == -1) {
        _DAT_00578e6c = 0xffffffff;
        _DAT_00578e5c = 0;
        _DAT_00578e60 = 0x14;
        DAT_004daae4 = thunk_FUN_004764e0(0x2a,&DAT_00578e28,0,1);
      }
    }
    else if ((DAT_005661c0 == 3) && (DAT_004daae4 == -1)) {
      _DAT_00578e6c = 0xffffffff;
      _DAT_00578e5c = 0;
      _DAT_00578e60 = 0x14;
      DAT_004daae4 = thunk_FUN_004764e0(0x12,&DAT_00578e28,0,1);
    }
  }
  else if ((((iVar5 == 1) || (iVar5 == 3)) && (DAT_005661c0 == 0)) && (DAT_004daae4 != -1)) {
    thunk_FUN_00479300(DAT_004daae4,1,0);
    DAT_004daae4 = -1;
  }
  thunk_FUN_004681e0();
  bVar1 = *(byte *)((int)&DAT_00578c98 + DAT_005660ac);
  if (DAT_004daad0 < 1) {
    if (DAT_004daae4 != -1) {
      thunk_FUN_00479300(DAT_004daae4,1,0);
      DAT_004daae4 = -1;
    }
    thunk_FUN_00464b90(uStack_98);
  }
  else if ((DAT_005661c0 == 1) || (DAT_005661c0 == 3)) {
    DAT_00578d08 = DAT_00578d08 + 1;
    if ((uint)(&DAT_00565d5c)[DAT_005660a4] <= DAT_00578d08) {
      DAT_00578d08 = DAT_00578d08 - (&DAT_00565d5c)[DAT_005660a4];
    }
    DAT_00578d0c = DAT_00578d0c + 1;
    if ((uint)(&DAT_00565d5c)[DAT_005660ac] <= DAT_00578d0c) {
      DAT_00578d0c = DAT_00578d0c - (&DAT_00565d5c)[DAT_005660ac];
    }
  }
  else if (DAT_005661c0 != 2) {
    iVar5 = thunk_FUN_004668c0();
    if (iVar5 == 0) {
      thunk_FUN_00464b90(uStack_98);
    }
    else if ((-1 < DAT_005660b0) && (DAT_005660b0 != -1)) {
      thunk_FUN_00479300(DAT_005660b0,0,0);
      DAT_005660b0 = -1;
    }
  }
  if (((bVar1 & 4) != 0) && ((*(byte *)((int)&DAT_00578c98 + DAT_005660ac) & 4) == 0)) {
    uVar8 = thunk_FUN_0049e620(DAT_00565d40,&DAT_00578d24,0x44000000,0x44800000,0,1);
    if (DAT_00566898 < 10) {
      fStack_9c = (float)DAT_00566898 * _DAT_004c7824;
    }
    else {
      fStack_9c = 1.0;
    }
    thunk_FUN_0049f750(uVar8,fStack_9c,1);
  }
  if (((*(byte *)((int)&DAT_00578c98 + DAT_005660ac) & 8) == 0) &&
     ((*(byte *)((int)&DAT_00578c98 + DAT_005660a4) & 8) == 0)) {
    DAT_00565acc = DAT_00565acc + 1;
    if (DAT_00565fec <= DAT_00565acc) {
      uVar6 = thunk_FUN_004991b0();
      DAT_00565acc = 0;
      DAT_00565fec = uVar6 % ((DAT_00565c74 - DAT_00565d54) + 1U) + DAT_00565d54;
      thunk_FUN_00465740(uStack_98);
      goto LAB_0046b538;
    }
  }
  else {
    DAT_00565acc = (&DAT_00565d5c)[DAT_0056594c];
    DAT_00565fec = DAT_00565acc * 2;
  }
  thunk_FUN_00465740(uStack_98);
LAB_0046b538:
  if ((DAT_00578de0 != 0) && (DAT_00578dec != 0)) {
    if (DAT_00565c70 == 0) {
      _DAT_00578de8 = _DAT_00578de8 + _DAT_004c736c;
      if (_DAT_004c7084 < _DAT_00578de8) {
        _DAT_00578de8 = 0.0;
      }
    }
    else {
      _DAT_00578de8 = _DAT_00578de8 - _DAT_004c736c;
    }
  }
  if ((DAT_005660c0 == 2) && (DAT_00565a7c < DAT_00566a2c)) {
    DAT_00565a7c = DAT_00565a7c + 1;
    fVar3 = (float)DAT_00565a7c / (float)DAT_00566a2c;
    DAT_00578d24 = (_DAT_005669b0 - _DAT_00565eec) * fVar3 + _DAT_00565eec;
    DAT_00578d28 = (_DAT_005669b4 - _DAT_00565ef0) * fVar3 + _DAT_00565ef0;
    DAT_00578d2c = (_DAT_005669b8 - _DAT_00565ef4) * fVar3 + _DAT_00565ef4;
  }
  thunk_FUN_00466300();
  if (DAT_00565d44 == 0) {
    thunk_FUN_00466de0(&fStack_94,0);
  }
  thunk_FUN_00467550(&fStack_94,uStack_88);
  thunk_FUN_00469c50();
  if (DAT_00578d10 == -999999) {
    DAT_00578d24 = DAT_00566a08;
    DAT_00578d28 = DAT_00566a0c;
    DAT_00578d2c = DAT_00566a10;
    DAT_00578d1c = DAT_00566a40;
    DAT_00578d20 = DAT_00566a44;
  }
  thunk_FUN_004695f0();
  DAT_00566b40 = DAT_00566b40 + 1;
  return;
}


