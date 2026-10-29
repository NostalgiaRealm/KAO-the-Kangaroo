/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040177b thunk_FUN_00465cb0
 * Signature and identifiers may be inferred. Body: 0040177b-0040177f
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00465cb0(void)

{
  float fVar1;
  bool bVar2;
  bool bVar3;
  ushort uVar4;
  undefined2 uVar5;
  ushort uVar6;
  undefined2 extraout_var;
  int iVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  int iVar10;
  float10 fVar11;
  float fStack_a4;
  undefined8 uStack_a0;
  float fStack_98;
  float fStack_94;
  double dStack_90;
  double dStack_88;
  float fStack_80;
  undefined8 uStack_7c;
  float fStack_74;
  double dStack_70;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_20;
  
  if ((DAT_005660a4 == DAT_005658ec) && (DAT_00578d08 == DAT_00566c3c)) {
    bVar2 = true;
  }
  else {
    bVar2 = false;
  }
  iVar10 = 0;
  if ((DAT_005660a4 == DAT_00569c88) && (DAT_00578d08 == DAT_00566b7c)) {
    bVar3 = true;
  }
  else {
    bVar3 = false;
  }
  if (bVar2) {
    DAT_00566018 = 0;
    if (bVar3) goto LAB_00465d13;
  }
  else {
    if (!bVar3) goto LAB_00465d88;
LAB_00465d13:
    DAT_00569c8c = 0;
  }
  thunk_FUN_004431f0();
  thunk_FUN_0040cca0(&DAT_00578d24,CONCAT22(extraout_var,DAT_00578d1c._2_2_));
  thunk_FUN_00465970(DAT_0063573c,DAT_00635738);
  thunk_FUN_00465970(DAT_00635744,DAT_00635740);
  thunk_FUN_00465970(DAT_0063574c,DAT_00635748);
  thunk_FUN_00465970(DAT_00635754,DAT_00635750);
LAB_00465d88:
  if ((((DAT_00566218 == 0) && (DAT_005660a4 == DAT_00566c78)) && (DAT_00578d08 == DAT_00566a78)) &&
     (0 < DAT_004daad8)) {
    uVar4 = DAT_00578d1c._2_2_ + 0x4000;
    puVar9 = (undefined4 *)0x0;
    DAT_00578d14 = CONCAT22(DAT_00578d14._2_2_,uVar4);
    DAT_005669e0 = 0;
    fStack_a4 = 3.37e+38;
    _DAT_00566c4c =
         DAT_00578d24 +
         _DAT_005669bc * (float)(&DAT_0062ac7c)[uVar4 >> 3] +
         _DAT_005669c4 * (float)(&DAT_00628c7c)[uVar4 >> 3];
    _DAT_00566c50 = DAT_00578d28 + _DAT_005669c0;
    _DAT_00566c54 =
         DAT_00578d2c +
         (_DAT_005669c4 * (float)(&DAT_0062ac7c)[uVar4 >> 3] -
         _DAT_005669bc * (float)(&DAT_00628c7c)[uVar4 >> 3]);
    if (0 < DAT_00513c30) {
      puVar8 = &DAT_00513c40;
      do {
        iVar7 = thunk_FUN_0040f010(puVar8,&uStack_a0);
        if (iVar7 != 0) {
          thunk_FUN_00428020(&dStack_88,&uStack_a0,&DAT_00566c4c);
          fpatan(-(float10)fStack_80,(float10)dStack_88._0_4_);
          uVar5 = __ftol(uVar4);
          uVar6 = thunk_FUN_00466290(uVar5);
          if (uVar6 < 0x2001) {
            uStack_7c = (double)CONCAT44(uStack_a0._4_4_ - _DAT_00566c50,
                                         (float)uStack_a0 - _DAT_00566c4c);
            fStack_74 = fStack_98 - _DAT_00566c54;
            fVar11 = (float10)thunk_FUN_00427fe0(&uStack_7c);
            if (fVar11 < (float10)fStack_a4) {
              fStack_a4 = (float)fVar11;
              puVar9 = puVar8;
            }
          }
        }
        iVar10 = iVar10 + 1;
        puVar8 = puVar8 + 0xb8;
      } while (iVar10 < DAT_00513c30);
    }
    DAT_00578e18 = puVar9;
    if (puVar9 != (undefined4 *)0x0) {
      if (DAT_00578d50 == 0) {
        DAT_004daad8 = DAT_004daad8 + -1;
      }
      DAT_00566218 = 1;
      DAT_00566b80 = 0;
      thunk_FUN_0040f010(puVar9,&DAT_00565a34);
      iVar10 = DAT_00578d14;
      uStack_a0._0_4_ = _DAT_00565a34 - _DAT_00566c4c;
      uStack_a0._4_4_ = _DAT_00565a38 - _DAT_00566c50;
      fStack_98 = _DAT_00565a3c - _DAT_00566c54;
      thunk_FUN_00466840(&uStack_a0,&uStack_a0,-DAT_00578d14);
      _DAT_005660b4 = (float)uStack_a0;
      _DAT_005660b8 = 0;
      _DAT_005660bc = 0;
      thunk_FUN_00466840(&DAT_005660b4,&DAT_005660b4,iVar10);
      _DAT_005661ac = uStack_a0._4_4_;
      _DAT_005661b0 = fStack_98;
      _DAT_005661a8 = 0;
      thunk_FUN_00466840(&DAT_005661a8,&DAT_005661a8,iVar10);
      _DAT_00565904 = ABS((float)uStack_a0);
      fVar1 = SQRT(fStack_98 * fStack_98 + uStack_a0._4_4_ * uStack_a0._4_4_);
      _DAT_00565900 = fVar1;
      fStack_94 = _DAT_00565904;
      fVar11 = (float10)FUN_004b4ac0();
      dStack_88 = (double)fVar11;
      fVar11 = (float10)FUN_004b4ac0();
      dStack_70 = (double)fVar11;
      dStack_90 = (double)(fVar11 + (float10)dStack_88);
      uStack_7c = (double)SQRT(fVar11 + (float10)dStack_88);
      fVar11 = (float10)FUN_004b4ac0();
      uStack_a0 = (double)fVar11;
      FUN_004b4ac0();
      FUN_004b4ac0();
      log2(((float10)uStack_7c - (float10)fStack_94) * (float10)fStack_94);
      log2(((float10)fVar1 + (float10)uStack_7c) * (float10)fVar1);
      iVar10 = __ftol();
      DAT_00565938 = iVar10 * 4;
      if (DAT_00565938 < 6) {
        DAT_00565938 = 5;
      }
      uStack_68 = DAT_00565918;
      uStack_64 = DAT_0056591c;
      uStack_60 = DAT_00565920;
      uStack_20 = 0;
      DAT_00565960 = thunk_FUN_004764e0(0x31,&uStack_68,0,1);
    }
  }
  return;
}

