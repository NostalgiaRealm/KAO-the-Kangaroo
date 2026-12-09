/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00455be0 FUN_00455be0
 * Signature and identifiers may be inferred. Body: 00455be0-00455ce2
 * Decompiler message: 
 */

void FUN_00455be0(int *param_1,int *param_2)

{
  bool bVar1;
  char cVar2;
  int *piVar3;
  WPARAM WVar4;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  undefined4 extraout_ECX_06;
  undefined4 uVar5;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 uVar6;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  
  if (param_2 != (int *)param_1[0x91]) {
    piVar3 = FUN_00441ec4(param_1);
    uVar5 = extraout_ECX;
    uVar6 = extraout_EDX;
    if (((piVar3 != (int *)0x0) && (param_1[0x91] != 0)) &&
       (bVar1 = thunk_FUN_0042f0ad(param_1[0x91],piVar3[0x82]), uVar5 = extraout_ECX_00,
       uVar6 = extraout_EDX_00, bVar1)) {
      FUN_004458bc(piVar3,(int *)param_1[0x91],extraout_ECX_00);
      uVar5 = extraout_ECX_01;
      uVar6 = extraout_EDX_01;
      if (param_1[0x91] != piVar3[0x82]) {
        WVar4 = FUN_00455784(param_1[0x91]);
        FUN_00455020(param_1,WVar4);
        return;
      }
    }
    if (param_2 != (int *)0x0) {
      FUN_0042c500(param_2,uVar6,uVar5);
      FUN_0042c1d4(param_2,CONCAT31((int3)((uint)extraout_EDX_02 >> 8),1),extraout_ECX_02);
      uVar5 = extraout_ECX_03;
      if (((piVar3 != (int *)0x0) && (param_1[0x91] != 0)) && (piVar3[0x82] == param_1[0x91])) {
        cVar2 = FUN_00403020(param_2,extraout_EDX_03,extraout_ECX_03);
        if (cVar2 == '\0') {
          FUN_004458bc(piVar3,param_1,extraout_ECX_04);
          uVar5 = extraout_ECX_06;
        }
        else {
          FUN_004458bc(piVar3,param_2,extraout_ECX_04);
          uVar5 = extraout_ECX_05;
        }
      }
    }
    if ((int *)param_1[0x91] != (int *)0x0) {
      FUN_0042c1d4((int *)param_1[0x91],0,uVar5);
    }
    param_1[0x91] = (int)param_2;
    if (((piVar3 != (int *)0x0) && (param_1[0x91] != 0)) && (piVar3[0x82] == param_1[0x91])) {
      FUN_004328e4((int *)param_1[0x91]);
    }
  }
  return;
}

