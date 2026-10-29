/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402de7 thunk_FUN_00408000
 * Signature and identifiers may be inferred. Body: 00402de7-00402deb
 * Decompiler message: 
 */

uint thunk_FUN_00408000(int param_1,int param_2,float param_3,float param_4)

{
  int iVar1;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  uint uVar2;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  undefined1 auStack_38 [12];
  undefined1 auStack_2c [16];
  undefined1 auStack_1c [28];
  
  fStack_68 = DAT_00578d24;
  fStack_64 = DAT_00578d28 + param_4;
  fStack_60 = DAT_00578d2c;
  uVar2 = 0;
  fStack_5c = *(float *)(param_1 + 8);
  fStack_58 = *(float *)(param_1 + 0xc) + param_4;
  fStack_54 = *(float *)(param_1 + 0x10);
  if (param_4 < 30.0) {
    thunk_FUN_00444d60(&fStack_68,auStack_1c,1,0);
  }
  iVar1 = thunk_FUN_00422060(auStack_2c,auStack_38,&fStack_68,&fStack_5c,1);
  if (iVar1 == 0) {
    if (param_2 != 0) {
      return 0;
    }
    uVar2 = 1;
  }
  fStack_50 = 0.0;
  fStack_4c = 0.0;
  fStack_48 = 0.0;
  thunk_FUN_00466840(&fStack_50,&fStack_50,CONCAT22(extraout_var,DAT_00578d1c._2_2_));
  fStack_68 = fStack_50 + fStack_68;
  fStack_64 = fStack_4c + fStack_64;
  fStack_60 = fStack_60 + fStack_48;
  fStack_44 = param_3 * -32.0;
  fStack_40 = 0.0;
  fStack_3c = 0.0;
  thunk_FUN_00466840(&fStack_44,&fStack_44,
                     CONCAT22(extraout_var_00,*(short *)(param_1 + 0x18) + 0x1000) << 3);
  fStack_5c = fStack_44 + fStack_5c;
  fStack_58 = fStack_40 + fStack_58;
  fStack_54 = fStack_54 + fStack_3c;
  iVar1 = thunk_FUN_00422060(auStack_2c,auStack_38,&fStack_68,&fStack_5c,1);
  fStack_68 = fStack_68 - fStack_50;
  fStack_64 = fStack_64 - fStack_4c;
  fStack_60 = fStack_60 - fStack_48;
  fStack_5c = fStack_5c - fStack_44;
  fStack_58 = fStack_58 - fStack_40;
  fStack_54 = fStack_54 - fStack_3c;
  if (iVar1 == 0) {
    if (param_2 != 0) {
      return 0;
    }
    uVar2 = uVar2 | 2;
  }
  fStack_50 = 0.0;
  fStack_4c = 0.0;
  fStack_48 = 0.0;
  thunk_FUN_00466840(&fStack_50,&fStack_50,CONCAT22(extraout_var_02,DAT_00578d1c._2_2_));
  fStack_68 = fStack_50 + fStack_68;
  fStack_40 = 0.0;
  fStack_3c = 0.0;
  fStack_64 = fStack_4c + fStack_64;
  fStack_60 = fStack_60 + fStack_48;
  fStack_44 = param_3 * 32.0;
  thunk_FUN_00466840(&fStack_44,&fStack_44,
                     CONCAT22(extraout_var_01,*(short *)(param_1 + 0x18) + 0x1000) << 3);
  fStack_5c = fStack_44 + fStack_5c;
  fStack_58 = fStack_40 + fStack_58;
  fStack_54 = fStack_54 + fStack_3c;
  iVar1 = thunk_FUN_00422060(auStack_2c,auStack_38,&fStack_68,&fStack_5c,1);
  if (iVar1 == 0) {
    uVar2 = uVar2 | 4;
    if (param_2 != 0) {
      return 0;
    }
  }
  else if (param_2 != 0) {
    return 1;
  }
  return uVar2;
}

