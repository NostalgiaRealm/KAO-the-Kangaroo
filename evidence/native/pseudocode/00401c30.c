// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401c30

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0046bfc0(int param_1)

{
  int iVar1;
  undefined2 extraout_var;
  uint uVar2;
  undefined2 extraout_var_00;
  uint uVar3;
  undefined4 uStack_90;
  undefined2 uStack_8c;
  undefined2 uStack_8a;
  undefined2 uStack_88;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 uStack_4c;
  undefined1 auStack_48 [72];
  
  if ((DAT_0055b07c != 0) && (iVar1 = thunk_FUN_00426280(), iVar1 != 0)) {
    (*DAT_005ccda8)(0x11,0);
    if ((param_1 == 0) && (DAT_00566218 != 0)) {
      thunk_FUN_0042cad0(&uStack_90);
      thunk_FUN_0042d0c0(&uStack_90,CONCAT22(extraout_var_00,DAT_005668a4));
      thunk_FUN_0042d230(&uStack_90,CONCAT22(extraout_var,DAT_00565a90));
      thunk_FUN_0042cef0(&uStack_90,&DAT_00565918);
      thunk_FUN_0042dc00(auStack_48,&uStack_90);
      uVar2 = thunk_FUN_00413dd0(&DAT_00566a80,0);
      thunk_FUN_004136d0(&DAT_00566a80,0,(uint)((int)DAT_00566b80 >> 2) % uVar2,0,
                         (((int)DAT_00566b80 >> 2) + 1U) % uVar2,
                         (float)(DAT_00566b80 & 3) * (float)_DAT_004c7140,auStack_48,0,3);
    }
    FUN_0046c3b0(&DAT_00566028,param_1);
    if ((DAT_0056607c._2_1_ == '\0') || (param_1 != 0)) {
      if (((param_1 == 1) && (((DAT_005581a8 == 0 && (DAT_005581a4 == 0)) && (DAT_00557d40 == 0))))
         && (((DAT_00578de0 != 0 && (DAT_00578df0 == 0)) || (0 < DAT_00578de4)))) {
        (*DAT_005ccda8)(5,2);
        FUN_004b364e(&uStack_90,s__4i__02i_004dc5ac,DAT_00578de4 / 0x7d,
                     ((DAT_00578de4 % 0x7d) * 100) / 0x7d);
        (*DAT_005ccda8)(0x10,1);
        thunk_FUN_00457bf0(&uStack_90,0x140,10,0x3f800000,0x3f800000,0,0xffffffff,1,1,0);
        (*DAT_005ccda8)(0x10,0);
      }
    }
    else {
      uStack_5c = DAT_0056606c;
      uStack_58 = DAT_00566070;
      uStack_54 = DAT_00566074;
      uStack_8c = 0;
      uStack_8a = 0;
      uStack_88 = DAT_00566078._2_2_;
      uStack_90 = 0x12;
      uStack_4c = 0x3f800000;
      thunk_FUN_004173b0(&DAT_00565968,DAT_0056607c._2_1_);
      (*DAT_005ccda8)(5,2);
      uVar2 = DAT_00566068;
      if (DAT_00578d6c <= DAT_00566068) {
        uVar2 = (DAT_00566068 - DAT_00578d70) % (DAT_00578d6c - DAT_00578d70) + DAT_00578d70;
      }
      uVar3 = DAT_00566068 + 1;
      if (DAT_00578d6c <= uVar3) {
        uVar3 = (uVar3 - DAT_00578d70) % (DAT_00578d6c - DAT_00578d70) + DAT_00578d70;
      }
      thunk_FUN_004112c0(&DAT_00565968,0,(float)uVar2,0,(float)uVar3,
                         (float)((float10)DAT_00566028 * (float10)_DAT_004c7140));
      thunk_FUN_00411970(&DAT_00565968,&uStack_90,0,3);
      DAT_00578d80 = 0;
    }
    (*DAT_005ccda8)(5,0);
    (*DAT_005ccda8)(0x11,1);
  }
  return;
}


