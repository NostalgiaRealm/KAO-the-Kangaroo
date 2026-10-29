/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402568 thunk_FUN_004671c0
 * Signature and identifiers may be inferred. Body: 00402568-0040256c
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004671c0(void)

{
  int iVar1;
  float *pfVar2;
  int iVar3;
  float *pfVar4;
  float10 fVar5;
  float fStack_74;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float afStack_5c [2];
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  
  if (DAT_00565964 != 0) {
    iVar1 = *(int *)(DAT_00565964 + 0x38);
    pfVar2 = (float *)((uint)*(ushort *)(DAT_00566098 + 0x12) * 0x10 + iVar1);
    iVar3 = (uint)*(ushort *)(DAT_00566098 + 0x10) * 0x10;
    fStack_74 = *pfVar2 - *(float *)(iVar3 + iVar1);
    pfVar4 = (float *)(iVar3 + iVar1);
    fStack_70 = pfVar2[1] - pfVar4[1];
    fStack_6c = pfVar2[2] - pfVar4[2];
    thunk_FUN_00428020(afStack_5c,(uint)*(ushort *)(DAT_00566098 + 0x14) * 0x10 + iVar1,pfVar4);
    thunk_FUN_00467500(&fStack_50,&fStack_74,afStack_5c);
    thunk_FUN_00467480(&fStack_50);
    fStack_44 = -(fStack_48 * pfVar4[2] + fStack_4c * pfVar4[1] + fStack_50 * *pfVar4);
    if (_DAT_0056699c * fStack_4c <= 0.0) {
      DAT_00565964 = 0;
      return;
    }
    thunk_FUN_00466f50(&fStack_40);
    fStack_74 = fStack_40 * _DAT_005669f4 + fStack_30 * _DAT_005669f8 + fStack_20 * _DAT_005669fc +
                fStack_10;
    fStack_70 = fStack_3c * _DAT_005669f4 + fStack_2c * _DAT_005669f8 + fStack_1c * _DAT_005669fc +
                fStack_c;
    fStack_6c = fStack_38 * _DAT_005669f4 + fStack_28 * _DAT_005669f8 + fStack_18 * _DAT_005669fc +
                fStack_8;
    afStack_5c[0] =
         _DAT_005660c4 * fStack_40 + fStack_30 * _DAT_005660c8 + fStack_20 * _DAT_005660cc +
         fStack_10;
    fStack_54 = fStack_38 * _DAT_005660c4 + fStack_28 * _DAT_005660c8 + fStack_18 * _DAT_005660cc +
                fStack_8;
    fStack_68 = fStack_74 - DAT_00578d24;
    fStack_64 = fStack_70 - DAT_00578d28;
    fStack_60 = fStack_6c - DAT_00578d2c;
    fVar5 = (float10)thunk_FUN_0040b190(&fStack_68);
    if (fVar5 <= (float10)_DAT_0056593c) {
      fpatan((float10)fStack_54 - (float10)fStack_6c,(float10)afStack_5c[0] - (float10)fStack_74);
      DAT_00578d24 = fStack_74;
      DAT_00578d28 = fStack_70;
      DAT_00578d2c = fStack_6c;
      DAT_00578d1c._2_2_ = __ftol();
    }
  }
  return;
}

