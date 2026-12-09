/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401438 thunk_FUN_0045d6f0
 * Signature and identifiers may be inferred. Body: 00401438-0040143c
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint thunk_FUN_0045d6f0(void)

{
  ushort uVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  bool bVar5;
  bool bVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  undefined4 *puVar11;
  int iVar12;
  undefined4 *puVar13;
  int iVar14;
  float10 fVar15;
  float10 extraout_ST0;
  float10 fVar16;
  float fStack_20;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  iVar7 = thunk_FUN_004a5600(6);
  if ((((iVar7 == 0) || (*(char *)((int)&DAT_00566bcc + DAT_005660ac) != DAT_00565fe0)) ||
      (DAT_004daad0 < 1)) || (DAT_0052486c == 0)) {
    iVar7 = thunk_FUN_004a5600(0);
    iVar14 = thunk_FUN_004a5600(3);
    iVar12 = thunk_FUN_004a5600(1);
    DAT_00566b54 = thunk_FUN_004a5600(2);
  }
  else {
    iVar7 = 0;
    iVar14 = 0;
    iVar12 = 0;
    DAT_00566b54 = 0;
  }
  DAT_00565c70 = iVar12;
  DAT_00566b4c = iVar14;
  DAT_00566bb4 = iVar7;
  DAT_00566b50 = thunk_FUN_004a5600(4);
  DAT_00566a3c = thunk_FUN_004a5600(10);
  DAT_00566a74 = thunk_FUN_004a5600(0xb);
  DAT_00565a80 = thunk_FUN_004a5600(0xc);
  iVar7 = thunk_FUN_004a5600(7);
  if ((iVar7 == 0) || (DAT_00566018 == 0)) {
    DAT_00566bc0 = 0;
  }
  else {
    DAT_00566bc0 = 1;
  }
  iVar7 = thunk_FUN_004a5600(8);
  if ((iVar7 == 0) || (DAT_00566bc8 = 1, DAT_00569c8c == 0)) {
    DAT_00566bc8 = 0;
  }
  iVar7 = thunk_FUN_004a5600(9);
  if ((((iVar7 == 0) || (DAT_00566218 != 0)) || (DAT_004daad8 < 1)) ||
     (DAT_00566bb8 = 1, DAT_005669e0 == 0)) {
    DAT_00566bb8 = 0;
  }
  DAT_00566a18 = thunk_FUN_004a5600(5);
  if (DAT_00566bb8 != 0) {
    puVar11 = (undefined4 *)0x0;
    uVar9 = (uint)(ushort)(DAT_00578d1c._2_2_ + 0x4000U);
    iVar7 = 0;
    fStack_20 = 3.37e+38;
    uVar1 = (ushort)(DAT_00578d1c._2_2_ + 0x4000U) >> 3;
    fVar3 = DAT_00578d24 +
            _DAT_005669bc * (float)(&DAT_0062ac7c)[uVar1] +
            _DAT_005669c4 * (float)(&DAT_00628c7c)[uVar1];
    fVar4 = DAT_00578d28 + _DAT_005669c0;
    fVar2 = DAT_00578d2c +
            (_DAT_005669c4 * (float)(&DAT_0062ac7c)[uVar1] -
            _DAT_005669bc * (float)(&DAT_00628c7c)[uVar1]);
    if (0 < DAT_00513c30) {
      puVar13 = &DAT_00513c40;
      do {
        iVar14 = thunk_FUN_0040f010(puVar13,&fStack_c);
        if (iVar14 != 0) {
          fVar15 = (float10)fStack_4 - (float10)fVar2;
          fpatan(-fVar15,(float10)fStack_c - (float10)fVar3);
          uVar8 = __ftol();
          uVar8 = uVar8 & 0xffff;
          if (uVar8 < uVar9) {
            uVar10 = uVar9 - uVar8;
            if (0x8000 < uVar10) {
              uVar10 = (uVar8 - uVar9) + 0x10000;
            }
          }
          else {
            uVar10 = uVar8 - uVar9;
            if (0x8000 < uVar10) {
              uVar10 = (uVar9 - uVar8) + 0x10000;
            }
          }
          if (((ushort)uVar10 < 0x2001) &&
             (fVar16 = (float10)fStack_8 - (float10)fVar4, fVar15 = (float10)(float)fVar15,
             fVar15 = extraout_ST0 * extraout_ST0 + fVar16 * fVar16 + fVar15 * fVar15,
             fVar15 < (float10)fStack_20)) {
            fStack_20 = (float)fVar15;
            puVar11 = puVar13;
          }
        }
        iVar7 = iVar7 + 1;
        puVar13 = puVar13 + 0xb8;
      } while (iVar7 < DAT_00513c30);
      if (puVar11 != (undefined4 *)0x0) goto LAB_0045d9b3;
    }
    DAT_00566bb8 = 0;
  }
LAB_0045d9b3:
  if ((DAT_00565a78 == (byte *)0x0) ||
     ((*(int *)(DAT_00565a78 + 0x6c) < 0 && ((*DAT_00565a78 & 1) == 0)))) {
    DAT_0056590c = 0;
  }
  else {
    DAT_0056590c = 1;
  }
  if ((DAT_00565c70 != 0) && (DAT_00566bb4 != 0)) {
    DAT_00566bb4 = 0;
    DAT_00565c70 = 0;
  }
  if ((DAT_00566b4c != 0) && (DAT_00566b54 != 0)) {
    DAT_00566b54 = 0;
    DAT_00566b4c = 0;
  }
  if ((DAT_00566a74 != 0) && (DAT_00566a3c != 0)) {
    DAT_00566a3c = 0;
    DAT_00566a74 = 0;
  }
  if (DAT_005658e0 == 0) {
    DAT_00565ff0 = 0;
    if ((0 < DAT_00566c34) && (DAT_00566c34 = DAT_00566c34 + -1, DAT_00566c34 == 0)) {
      DAT_00565954 = 0;
    }
  }
  else {
    DAT_00565ff0 = DAT_00565ff0 + 1;
    if (10 < DAT_00565ff0) {
      DAT_00565954 = 1;
      DAT_00566c34 = 10;
    }
  }
  if (DAT_00566198 != 0) {
    DAT_00566c30 = 0;
  }
  if ((0.8 < DAT_0056608c) ||
     ((DAT_00566098 != 0 && ((*(byte *)(DAT_00566098 + 0x19) & 0x80) != 0)))) {
    iVar7 = 1;
  }
  else {
    iVar7 = 0;
  }
  if (DAT_00566198 == 0) {
LAB_0045daeb:
    iVar7 = DAT_00578e00;
    if (DAT_00566c74 < 8) goto LAB_0045daff;
    DAT_00578e00 = 0;
LAB_0045db2c:
    if (DAT_00565954 == 0) goto LAB_0045db3b;
    _DAT_00578e04 = 1;
  }
  else {
    if (iVar7 != 0) {
      DAT_00578e00 = 1;
    }
    if (DAT_00578e08 != 0) goto LAB_0045daeb;
LAB_0045daff:
    DAT_00578e00 = iVar7;
    if (DAT_00578e00 != 0) {
      DAT_00565954 = 0;
      DAT_00566c34 = 0;
      DAT_00565ff0 = 0;
    }
    if ((DAT_00566c74 >= 8) || (DAT_0056608c <= 0.8)) goto LAB_0045db2c;
LAB_0045db3b:
    _DAT_00578e04 = 0;
  }
  if ((((DAT_00565a80 != 0) && (DAT_00566c30 == 0)) && (DAT_00578e00 == 0)) && (_DAT_00578e04 == 0))
  {
    DAT_00565a80 = 0;
  }
  iVar7 = DAT_00565a80;
  if (DAT_00565a80 == 0) {
    DAT_00566004 = 0;
LAB_0045db7a:
    if (DAT_00566c30 == DAT_00565a80) goto LAB_0045db93;
    DAT_00566004 = -(uint)(DAT_00565a80 != 0) & DAT_00557d3c;
  }
  else {
    if (-1 < (int)DAT_00566004) goto LAB_0045db7a;
LAB_0045db93:
    if ((DAT_00565a80 != 0) && (DAT_00569c80 + DAT_00566004 <= DAT_00557d3c)) {
      DAT_00566004 = 0xffffffff;
      DAT_00565a80 = 0;
    }
  }
  DAT_00566c30 = iVar7;
  bVar5 = false;
  DAT_00578e08 = DAT_00566198;
  DAT_00566214 = 0;
  DAT_00566210 = 0;
  _DAT_005661a0 = 0;
  if (DAT_0056619c < DAT_00566898) {
    DAT_00566214 = 1;
  }
  else if (DAT_00565aa0 < DAT_00566898) {
    DAT_00566210 = 1;
  }
  else if (DAT_00578cfc < DAT_00566898) {
    bVar5 = true;
    _DAT_005661a0 = 1;
  }
  if (DAT_00566198 == 0) {
    DAT_00566c74 = DAT_00566c74 + 1;
    DAT_00566b6c = 0;
    if ((9 < DAT_00566c74) && (DAT_0056608c <= 0.8)) {
      bVar6 = false;
      _DAT_00565ff4 = 0;
      goto LAB_0045dc64;
    }
  }
  else {
    DAT_00566c74 = 0;
    DAT_00566b6c = DAT_00566b6c + 1;
  }
  bVar6 = true;
  _DAT_00565ff4 = 1;
  if (DAT_00566198 != 0) {
    DAT_00566018 = 1;
    DAT_00569c8c = 1;
    DAT_005669e0 = 1;
  }
LAB_0045dc64:
  uVar9 = 0;
  if (DAT_00566bb4 != 0) {
    uVar9 = 2;
  }
  if (DAT_00565c70 != 0) {
    uVar9 = uVar9 | 4;
  }
  if (DAT_00566a74 != 0) {
    uVar9 = uVar9 | 8;
  }
  if (DAT_00566a3c != 0) {
    uVar9 = uVar9 | 0x10;
  }
  if (DAT_00566b4c != 0) {
    uVar9 = uVar9 | 0x20;
  }
  if (DAT_00566b54 != 0) {
    uVar9 = uVar9 | 0x40;
  }
  if (DAT_00566b50 != 0) {
    uVar9 = uVar9 | 0x80;
  }
  if (DAT_00566bc0 != 0) {
    uVar9 = uVar9 | 0x100;
  }
  if (DAT_00566bc8 != 0) {
    uVar9 = uVar9 | 0x200;
  }
  if (DAT_00566bb8 != 0) {
    uVar9 = uVar9 | 0x400;
  }
  if (DAT_00565a80 != 0) {
    uVar9 = uVar9 | 0x800;
  }
  if (uVar9 == 0) {
    uVar9 = 1;
  }
  if ((DAT_00565a6c != 0) && (DAT_00566198 != 0)) {
    uVar9 = uVar9 | 0x10000;
  }
  if (DAT_00565d50 != 0) {
    uVar9 = uVar9 | 0x1000;
  }
  if (DAT_00565c6c != 0) {
    uVar9 = uVar9 | 0x2000;
  }
  if ((DAT_00565d50 != 0) || (DAT_00565c6c != 0)) {
    uVar9 = uVar9 | 0x4000;
  }
  if (DAT_00565a88 != 0) {
    uVar9 = uVar9 | 0x8000;
  }
  if (DAT_00566994 != 0) {
    uVar9 = uVar9 | 0x20000;
  }
  if (DAT_005668bc != 0) {
    uVar9 = uVar9 | 0x40000;
  }
  if (DAT_005668c0 != 0) {
    uVar9 = uVar9 | 0x80000;
  }
  if (DAT_005668b0 != 0) {
    uVar9 = uVar9 | 0x100000;
  }
  if (DAT_005668b8 != 0) {
    uVar9 = uVar9 | 0x200000;
  }
  if (DAT_005668a8 != 0) {
    uVar9 = uVar9 | 0x400000;
  }
  if (DAT_005668ac != 0) {
    uVar9 = uVar9 | 0x800000;
  }
  if (DAT_0056590c != 0) {
    uVar9 = uVar9 | 0x1000000;
  }
  if (bVar5) {
    uVar9 = uVar9 | 0x2000000;
  }
  if (DAT_00566210 != 0) {
    uVar9 = uVar9 | 0x4000000;
  }
  if (DAT_00566214 != 0) {
    uVar9 = uVar9 | 0x8000000;
  }
  if (bVar6) {
    uVar9 = uVar9 | 0x20000000;
  }
  if (DAT_005661c0 != 0) {
    uVar9 = uVar9 | 0x40000000;
  }
  if (DAT_00565fc8 != 0) {
    uVar9 = uVar9 | 0x80000000;
  }
  DAT_00565c6c = 0;
  DAT_00565d50 = 0;
  DAT_00565a88 = 0;
  return uVar9;
}

