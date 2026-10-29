// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0040138e

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0045f4b0(void)

{
  float fVar1;
  bool bVar2;
  int iVar3;
  uint *puVar4;
  ushort uVar5;
  int iVar6;
  uint uVar7;
  uint *puVar8;
  uint uVar9;
  bool bVar10;
  uint uVar11;
  float fStack_4c;
  float fStack_40;
  float fStack_3c;
  uint uStack_38;
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  float fStack_20;
  undefined1 auStack_1c [16];
  int iStack_c;
  
  uVar11 = DAT_00565914;
  bVar2 = false;
  DAT_00566a34 = 0;
  if ((*(byte *)((int)&DAT_00578c98 + DAT_005660ac) & 1) != 0) {
    DAT_00566088 = 0;
    _DAT_00566c64 = 0;
    DAT_0056608c = 0;
    _DAT_00566c68 = 0;
    _DAT_00566090 = 0;
    DAT_00565914 = 0;
    DAT_00566c5c = 0;
    _DAT_00566094 = 0.0;
    _DAT_00566c6c = 0;
    return;
  }
  if (DAT_00566230 == 0) {
    fStack_4c = 0.0;
    DAT_00566c5c = 0;
  }
  else {
    fVar1 = _DAT_00566a30;
    if (DAT_005661c0 == 2) {
      fVar1 = *(float *)(DAT_00578de0[0x67] + 0x32c);
    }
    if (DAT_00565908 == 0) {
      fStack_4c = DAT_00565ac4;
      DAT_00566c5c = DAT_00566c5c + 1;
      DAT_00565ac4 = DAT_00565ac4 - fVar1;
    }
    else {
      fStack_4c = -fVar1;
      DAT_00566c5c = DAT_00566c5c + 1;
    }
  }
  uStack_38 = -(uint)(DAT_0056609c != 0) & (uint)DAT_005660a0;
  fStack_34 = DAT_00578d24;
  fStack_30 = DAT_00578d28 - _DAT_00578de8;
  fStack_2c = DAT_00578d2c;
LAB_0045f5df:
  bVar10 = DAT_005661c0 != 2;
  if (DAT_00565a2c != (uint *)0x0) {
    *DAT_00565a2c = *DAT_00565a2c | 8;
  }
  DAT_00566c7c = thunk_FUN_00444d60(&fStack_34,&DAT_00566088,(-(uint)bVar10 & 0xfffffff1) + 0x10 | 8
                                    ,0x42480000);
  fStack_30 = _DAT_00578de8 + fStack_30;
  if (DAT_00565a2c != (uint *)0x0) {
    *DAT_00565a2c = *DAT_00565a2c & 0xfffffff7;
  }
  if (DAT_00566c7c == 0) {
    DAT_00565914 = (DAT_005660ac != DAT_005661d0) - 1 & 5;
    if (DAT_00578d88 == 0) {
      fStack_30 = -65536.0;
    }
    else {
      fStack_30 = DAT_00578d28;
    }
    uVar9 = 0;
    _DAT_00566094 = -fStack_30;
    DAT_0056622c = 0;
    DAT_00565a6c = 0;
    DAT_00566088 = 0;
    DAT_0056608c = 0x3f800000;
    _DAT_00566090 = 0;
    iVar6 = DAT_00635740;
    puVar8 = DAT_00635744;
    if (DAT_00566b40 == 0) {
      for (; iVar6 != 0; iVar6 = iVar6 + -1) {
        if (((((puVar8 != DAT_00578de0) && ((float)puVar8[2] < DAT_00578d28)) &&
             ((float)puVar8[1] <= DAT_00578d24 + _DAT_004c77cc)) &&
            (((float)puVar8[3] <= DAT_00578d2c + _DAT_004c77cc &&
             (DAT_00578d24 - _DAT_004c77cc <= (float)puVar8[4])))) &&
           (DAT_00578d2c - _DAT_004c77cc <= (float)puVar8[6])) goto LAB_0045f9ab;
        puVar8 = puVar8 + 0x80;
      }
      puVar8 = DAT_0063573c;
      for (iVar6 = DAT_00635738 + DAT_00635748; iVar3 = DAT_00635750, puVar4 = DAT_00635754,
          iVar6 != 0; iVar6 = iVar6 + -1) {
        if (((puVar8 != DAT_00578de0) && ((float)puVar8[2] < DAT_00578d28)) &&
           (((float)puVar8[1] <= DAT_00578d24 + _DAT_004c77cc &&
            ((((float)puVar8[3] <= DAT_00578d2c + _DAT_004c77cc &&
              (DAT_00578d24 - _DAT_004c77cc <= (float)puVar8[4])) &&
             (DAT_00578d2c - _DAT_004c77cc <= (float)puVar8[6])))))) goto LAB_0045f9ab;
        puVar8 = puVar8 + 0x80;
      }
      for (; iVar3 != 0; iVar3 = iVar3 + -1) {
        if (((puVar4 != DAT_00578de0) && ((float)puVar4[2] < DAT_00578d28)) &&
           ((((float)puVar4[1] <= DAT_00578d24 + _DAT_004c77cc &&
             (((float)puVar4[3] <= DAT_00578d2c + _DAT_004c77cc &&
              (DAT_00578d24 - _DAT_004c77cc <= (float)puVar4[4])))) &&
            (DAT_00578d2c - _DAT_004c77cc <= (float)puVar4[6])))) goto LAB_0045f9ab;
        puVar4 = puVar4 + 0x80;
      }
      goto LAB_0045f9da;
    }
    goto LAB_0045f9e1;
  }
  DAT_0056622c = (*(ushort *)(DAT_00566098 + 0x18) & 0x2000) >> 0xd;
  uVar7 = (*(byte *)(DAT_00566098 + 0x18) & 0x3c) >> 2;
  DAT_00565a6c = DAT_005668bc;
  uVar9 = (*(ushort *)(DAT_00566098 + 0x18) & 0x1000) >> 0xc;
  if ((((DAT_005661c0 == 2) && (DAT_00566198 != 0)) && (uVar7 != 3)) &&
     (((uVar7 != 2 && (DAT_005660a0 != (uint *)0x0)) && ((DAT_005660a0[0xd] & 0x4000) == 0)))) {
    bVar2 = true;
  }
  DAT_00565914 = uVar7;
  DAT_00566b64 = fStack_30;
  if ((uVar7 == 7) && ((uVar11 != 7 || (0x1f < (uint)(DAT_00557d3c - DAT_00565d58))))) {
    fStack_28 = DAT_00578d24;
    fStack_24 = DAT_00578d28;
    fStack_20 = DAT_00578d2c;
    iVar6 = thunk_FUN_00444d60(&fStack_28,auStack_1c,0,0x43160000);
    if ((iVar6 != 0) && ((*(byte *)(iStack_c + 0x18) & 0x3c) == 0x18)) {
      DAT_00566a7c = fStack_24;
    }
    DAT_00565d58 = DAT_00557d3c;
  }
  if (DAT_00566b40 == 0) {
    iVar6 = thunk_FUN_004a09f0(&fStack_40,&DAT_00578d24);
    if ((iVar6 == 0) || (fStack_40 - (float)_DAT_004c77d0 <= DAT_00578d28)) {
      DAT_00578d84 = 0;
    }
    else {
      DAT_00578d84 = DAT_00578d84 + 4;
    }
  }
  goto LAB_0045f9e3;
LAB_0045f9ab:
  iVar6 = thunk_FUN_004a09f0(&fStack_3c,&DAT_00578d24);
  if ((iVar6 != 0) && (DAT_00578d28 < fStack_3c - (float)_DAT_004c72b0)) {
LAB_0045f9da:
    DAT_00578d84 = DAT_00578d84 + 4;
  }
LAB_0045f9e1:
  uVar7 = 0;
LAB_0045f9e3:
  bVar10 = fStack_30 + (float)_DAT_004c7460 < DAT_00578d28;
  if (bVar10) {
    DAT_0056609c = 0;
    DAT_005660a0 = (uint *)0x0;
  }
  DAT_00566198 = (uint)!bVar10;
  DAT_00566994 = (uint)(uVar7 == 0);
  DAT_005668bc = (uint)(uVar7 == 1);
  DAT_005668c0 = (uint)(uVar7 == 2);
  DAT_005668b0 = (uint)(uVar7 == 3);
  DAT_005668b8 = (uint)(uVar7 == 4);
  DAT_005668a8 = (uint)(uVar7 == 5);
  DAT_005668ac = (uint)(uVar7 == 6);
  DAT_005669a0 = (uint)(uVar7 == 7);
  if (!bVar10) {
    if (DAT_004d2d48 == 1) {
      _DAT_00565944 = 0xf;
    }
    else {
      _DAT_00565944 = (-(uint)(DAT_004d2d48 != 2) & 5) + 0x14;
    }
    if (DAT_00565914 == 9) {
      if (DAT_004daad0 < _DAT_00565944) {
        thunk_FUN_00463690(0,_DAT_00565944,1);
        if (DAT_005660b0 != -1) {
          thunk_FUN_00479300(DAT_005660b0,0,0);
          DAT_005660b0 = -1;
          DAT_005669d0 = 1;
          goto LAB_0045fb6e;
        }
      }
      else {
        thunk_FUN_00463690(0,_DAT_00565944,1);
        if (DAT_005660b0 == -1) {
          _DAT_00578ed4 = 0xffffffff;
          _DAT_00578ec4 = 2;
          _DAT_00578ec8 = 0x14;
          DAT_005660b0 = thunk_FUN_004764e0(0x12,&DAT_00578e90,0,1);
        }
      }
      DAT_005669d0 = 1;
      goto LAB_0045fb6e;
    }
    if (DAT_005660b0 != -1) {
      thunk_FUN_00479300(DAT_005660b0,0,0);
      DAT_005660b0 = -1;
    }
  }
  DAT_005669d0 = 0;
LAB_0045fb6e:
  DAT_00566a34 = 0;
  if (DAT_00578de0 == (uint *)0x0) {
    uVar11 = -(uint)(DAT_0056609c != 0) & (uint)DAT_005660a0;
    if (((((DAT_00566b40 == 0) && (uVar11 != 0)) && ((*(uint *)(uVar11 + 0x34) & 0x2000) != 0)) &&
        (((*(uint *)(uVar11 + 0x34) & 0x80000000) == 0 &&
         (iVar6 = thunk_FUN_00444d60(&fStack_34,auStack_1c,0x10,0x42480000), iVar6 != 0)))) &&
       ((uVar5 = *(ushort *)(iStack_c + 0x18) & 0x3c, uVar5 == 0xc || (uVar5 == 8)))) {
      thunk_FUN_0045f320(uVar11);
    }
    goto LAB_0045fe52;
  }
  if (bVar2) {
    DAT_00578d20 = 0;
    DAT_00578d1c._0_2_ = 0;
    DAT_00578d7c = 2;
    DAT_00578de0[0x43] = 1;
    thunk_FUN_004ab700(DAT_00578de0,0x3f800000,0x3f800000,0x3e4ccccd,0x3f800000,0,1);
    DAT_00578de0[0x18] = 0;
    DAT_004daad0 = DAT_004daad0 - 100;
    DAT_00578de0 = (uint *)0x0;
    if ((int)DAT_004daad0 < 1) {
      DAT_004daad0 = 0;
      DAT_00566998 = 999999;
      thunk_FUN_0042ebd0(s___4i__Hurt_004db0c8,DAT_00557d3c);
    }
    goto LAB_0045fe4c;
  }
  if (DAT_00566198 == 0) goto LAB_0045fea3;
  if ((DAT_00565914 == 3) || (DAT_00565914 == 2)) goto LAB_0045fe52;
  if ((DAT_005661c0 != 2) || ((DAT_005660a0[0xd] & 0x8000) == 0)) goto LAB_0045fd35;
  thunk_FUN_004ab700(DAT_005660a0,0x3f800000,0x3f800000,0x3e4ccccd,0x3f800000,0x8000,1);
  *DAT_005660a0 = *DAT_005660a0 | 1;
  *DAT_005660a0 = *DAT_005660a0 | 0x10;
  goto LAB_0045f5df;
LAB_0045fd35:
  thunk_FUN_0042ca40(DAT_00578de0[0x67],0);
  DAT_00578de0[0xd] = DAT_00578de0[0xd] | 0x80000000;
  *DAT_00578de0 = *DAT_00578de0 | 1;
  if ((DAT_005660a0 == (uint *)0x0) || ((DAT_005660a0[0xd] & 0x4000) == 0)) {
    DAT_00578d20 = 0;
    DAT_00578d1c._0_2_ = 0;
    DAT_00578d7c = 2;
    DAT_00578de0[0x43] = 1;
    thunk_FUN_004ab700(DAT_00578de0,0x3f800000,0x3f800000,0x3e4ccccd,0x3f800000,0,1);
    DAT_00578de0[0x18] = 0;
    DAT_004daad0 = DAT_004daad0 - 100;
    DAT_00578de0 = (uint *)0x0;
    if ((int)DAT_004daad0 < 1) {
      DAT_004daad0 = 0;
      DAT_00566998 = 999999;
      thunk_FUN_0042ebd0(s___4i__Hurt_004db0c8,DAT_00557d3c);
    }
  }
  if (((DAT_00578de0 != (uint *)0x0) && (DAT_00578dec == 0)) && (DAT_00578df4 == 0)) {
    *DAT_00578de0 = *DAT_00578de0 & 0xfffffffe;
    *DAT_00578de0 = *DAT_00578de0 & 0xffffffef;
  }
  DAT_00578de0 = (uint *)0x0;
LAB_0045fe4c:
  DAT_005661c0 = 0;
LAB_0045fe52:
  if (((DAT_00566198 != 0) && (DAT_005660a0 != (uint *)0x0)) && ((int)DAT_005660a0[0x1b] < 0)) {
    if ((DAT_005660a0[0xd] & 0x8000) != 0) {
      thunk_FUN_004ab700(DAT_005660a0,0x3f800000,0x3f800000,0x3e4ccccd,0x3f800000,0x8000,1);
    }
    DAT_005660a0[0x22] = 1;
  }
LAB_0045fea3:
  DAT_00565964 = -(uint)(DAT_0056609c != 0) & (uint)DAT_005660a0;
  if (uStack_38 == DAT_00565964) {
    if ((DAT_00565964 != 0) && (*(int *)(DAT_00565964 + 0x18c) != 0)) {
      if ((DAT_00565a94 == 0) ||
         (*(short *)(DAT_00566098 + 0x1a) == *(short *)(DAT_00565a94 + 0x1a))) {
        DAT_00565a94 = DAT_00566098;
      }
      else {
        DAT_00566a34 = 1;
        DAT_00565a94 = DAT_00566098;
      }
    }
  }
  else {
    DAT_00566a34 = 1;
    if ((DAT_00565964 == 0) || (*(int *)(DAT_00565964 + 0x18c) == 0)) {
      DAT_00565a94 = 0;
    }
    else {
      DAT_00565a94 = DAT_00566098;
    }
  }
  if (DAT_00578d28 <= fStack_30 + _DAT_004c707c) {
    _DAT_00565ac0 = 0;
    DAT_00565ac4 = 0.0;
    fStack_4c = fStack_30;
    _DAT_00565ac8 = 0;
    DAT_00565d50 = 1;
    if (uVar9 == 0) {
      if (((DAT_0056609c == 0) || (DAT_005660a0 == (uint *)0x0)) ||
         (uVar11 = DAT_005660a0[0x20], uVar11 == 0)) goto LAB_00460065;
    }
    else {
      uVar11 = 0x14;
    }
    iVar6 = thunk_FUN_00463690(0,uVar11,0);
    if ((iVar6 != 0) && (DAT_005660a0[0x3e] != 0)) {
      DAT_00565a2c = DAT_005660a0;
    }
    goto LAB_00460065;
  }
  fStack_4c = DAT_00578d28 + fStack_4c;
  if (fStack_30 < fStack_4c) {
    if (_DAT_00569c90 < fStack_4c - fStack_30) {
      DAT_00565a88 = 1;
    }
  }
  else {
    fStack_4c = fStack_30;
    DAT_00566c30 = 0;
    DAT_00566004 = 0;
    if (DAT_00565ad0 < DAT_00566c5c) {
      if (DAT_00565c7c <= DAT_00566c5c) {
        DAT_00565c6c = 1;
        DAT_00566c5c = 0;
        goto LAB_00460051;
      }
      DAT_00565d50 = 1;
    }
    DAT_00566c5c = 0;
  }
LAB_00460051:
  if (DAT_00578da0 != 0) {
    DAT_00565c6c = 1;
    DAT_00565d50 = 1;
  }
LAB_00460065:
  DAT_00578d28 = fStack_4c;
  if (DAT_00565a6c == 0) {
    _DAT_00566c64 = 0;
    _DAT_00566c68 = 0;
    _DAT_00566c6c = 0;
  }
  if (((DAT_00566008 == 0) || (DAT_00565914 != 7)) || (DAT_00565fb8 = 1, DAT_00566a7c <= fStack_4c))
  {
    DAT_00565fb8 = 0;
  }
  return;
}


