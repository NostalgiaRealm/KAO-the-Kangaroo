/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00443978 FUN_00443978
 * Signature and identifiers may be inferred. Body: 00443978-00443a81
 * Decompiler message: 
 */

void FUN_00443978(int *param_1,int *param_2,undefined4 param_3)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  char cVar5;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX;
  
  cVar5 = (char)param_3;
  FUN_0042b890(param_1,(int)param_2,cVar5);
  if (cVar5 == '\0') {
    uVar2 = FUN_00402fbc(param_2,(int)&PTR_FUN_00436cdc);
    if ((char)uVar2 == '\0') {
      if (((((*(byte *)(param_1 + 8) & 1) == 0) && (param_1[0x8c] == 0)) &&
          (param_1 == (int *)param_2[1])) &&
         (uVar2 = FUN_00402fbc(param_2,(int)&PTR_FUN_00439b28), (char)uVar2 != '\0')) {
        FUN_00444d10(param_1,param_2);
      }
    }
    else {
      if (param_1[0xb2] == 0) {
        iVar3 = FUN_00402e14((int *)&PTR_reviewed_launcher_0040f888_0040e1e8,'\x01',extraout_ECX_00)
        ;
        param_1[0xb2] = iVar3;
      }
      FUN_0040f704((int *)param_1[0xb2],(int)param_2);
    }
  }
  else if (cVar5 == '\x01') {
    piVar1 = (int *)param_1[0xb2];
    uVar2 = extraout_ECX;
    if ((piVar1 == (int *)0x0) ||
       (uVar4 = FUN_00402fbc(param_2,(int)&PTR_FUN_00436cdc), uVar2 = extraout_ECX_01,
       (char)uVar4 == '\0')) {
      if (param_2 == (int *)param_1[0x8c]) {
        FUN_00444d10(param_1,(int *)0x0);
        uVar2 = extraout_ECX_02;
      }
      if (param_2 == (int *)param_1[0x90]) {
        FUN_00444ce8(param_1,0,uVar2);
        uVar2 = extraout_ECX_03;
      }
      if (param_2 == (int *)param_1[0x92]) {
        FUN_00444cc4((int)param_1,(int *)0x0,uVar2);
      }
    }
    else {
      FUN_0040f9f8(piVar1,(int)param_2);
    }
  }
  if (param_1[0x8e] != 0) {
    (**(code **)(*(int *)param_1[0x8e] + 0x10))((int *)param_1[0x8e],param_2,param_3);
  }
  return;
}

