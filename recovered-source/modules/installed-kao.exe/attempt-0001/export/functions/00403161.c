/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00403161 thunk_FUN_00469380
 * Signature and identifiers may be inferred. Body: 00403161-00403165
 * Decompiler message: 
 */

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00469380(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  float fStack_1210;
  undefined4 uStack_120c;
  float fStack_1208;
  undefined4 uStack_1204;
  undefined1 auStack_1200 [24];
  int aiStack_11e8 [1145];
  undefined4 uStack_4;
  
  uStack_4 = 0x46938a;
  if (DAT_00578de0 != 0) {
    if (*(int *)(*(int *)(DAT_00578de0 + 0x19c) + 0x3d0) == 0) {
      uStack_120c = DAT_00578d24;
      uStack_1204 = DAT_00578d2c;
      fStack_1210 = *(float *)(*(int *)(DAT_00578de0 + 0x19c) + 0x3d4);
      if (DAT_00578dec == 0) {
        _DAT_00566b98 = fStack_1210 + fStack_1210 + DAT_00578d28;
      }
      else {
        _DAT_00566b98 = DAT_00578d28 - (fStack_1210 + fStack_1210);
      }
      _DAT_00566b94 = DAT_00578d24;
      _DAT_00566b9c = DAT_00578d2c;
      fStack_1208 = _DAT_00566b98;
      iVar2 = thunk_FUN_00425240(auStack_1200,0x80,&uStack_120c,fStack_1210,0x15);
      if (iVar2 == 0) {
        return;
      }
      piVar3 = aiStack_11e8;
      do {
        iVar1 = *piVar3;
        if ((iVar1 != 0) && ((*(uint *)(iVar1 + 0x34) & 0x8000) != 0)) {
          thunk_FUN_004ab700(iVar1,0x3f800000,0x3f800000,0x3e4ccccd,0x3f800000,0x8000,1);
        }
        piVar3 = piVar3 + 9;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    else {
      iVar2 = thunk_FUN_00424840(DAT_00578de0,&fStack_1210,0x15);
      if (iVar2 == 0) {
        return;
      }
      if ((fStack_1210 != 0.0) && ((*(uint *)((int)fStack_1210 + 0x34) & 0x8000) != 0)) {
        thunk_FUN_004ab700(fStack_1210,0x3f800000,0x3f800000,0x3e4ccccd,0x3f800000,0x8000,1);
      }
    }
    DAT_00578d20 = 0;
    DAT_00578d1c._0_2_ = 0;
    DAT_00578d7c = 2;
    *(undefined4 *)(DAT_00578de0 + 0x10c) = 1;
    thunk_FUN_004ab700(DAT_00578de0,0x3f800000,0x3f800000,0x3e4ccccd,0x3f800000,0,1);
    *(undefined4 *)(DAT_00578de0 + 0x60) = 0;
    DAT_004daad0 = DAT_004daad0 + -100;
    DAT_00578de0 = 0;
    if (DAT_004daad0 < 1) {
      DAT_004daad0 = 0;
      DAT_00566998 = 999999;
      thunk_FUN_0042ebd0(s___4i__Hurt_004db0c8,DAT_00557d3c);
    }
    DAT_00578de0 = 0;
    DAT_005661c0 = 0;
  }
  return;
}

