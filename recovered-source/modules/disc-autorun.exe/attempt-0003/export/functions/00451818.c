/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00451818 FUN_00451818
 * Signature and identifiers may be inferred. Body: 00451818-004518a6
 * Decompiler message: 
 */

void FUN_00451818(int *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int *piVar5;
  undefined1 uVar6;
  RECT *pRVar7;
  RECT local_14;
  
  piVar1 = (int *)FUN_00451568(*(int *)(param_4 + -4));
  (**(code **)(*piVar1 + 0x40))(piVar1,param_1[10]);
  (**(code **)(*piVar1 + 0x34))(piVar1,param_1[9]);
  iVar2 = FUN_0041c4a0(piVar1);
  FUN_00417678(*(int **)(iVar2 + 0x14),0xff00ff);
  uVar3 = (**(code **)(*piVar1 + 0x20))();
  pRVar7 = &local_14;
  uVar4 = (**(code **)(*piVar1 + 0x2c))();
  FUN_0040ede8(0,0,uVar4,&pRVar7->left,uVar3);
  pRVar7 = &local_14;
  piVar5 = (int *)FUN_0041c4a0(piVar1);
  FUN_00417a1c(piVar5,pRVar7);
  uVar3 = 0;
  uVar6 = 1;
  iVar2 = FUN_0041c4a0(piVar1);
  FUN_00438768(param_1,iVar2,0,uVar6,param_2,uVar3);
  return;
}

