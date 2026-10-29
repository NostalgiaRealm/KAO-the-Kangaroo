/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042cfe0 FUN_0042cfe0
 * Signature and identifiers may be inferred. Body: 0042cfe0-0042d07e
 * Decompiler message: 
 */

char FUN_0042cfe0(int *param_1,undefined4 *param_2)

{
  char cVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 local_2c [4];
  undefined4 auStack_1c [4];
  
  puVar6 = local_2c;
  for (iVar5 = 4; iVar5 != 0; iVar5 = iVar5 + -1) {
    *puVar6 = *param_2;
    param_2 = param_2 + 1;
    puVar6 = puVar6 + 1;
  }
  if ((int *)param_1[0x24] != (int *)0x0) {
    cVar1 = FUN_00403020((int *)param_1[0x24],0,param_1);
    if (cVar1 == '\0') {
      cVar1 = '\0';
      goto LAB_0042d018;
    }
  }
  cVar1 = '\x01';
LAB_0042d018:
  if (cVar1 != '\0') {
    piVar2 = FUN_0042dc58(param_1,local_2c);
    if (piVar2 == (int *)0x0) {
      FUN_00403020(param_1,0,local_2c);
    }
    else {
      uVar3 = FUN_0042bd64(piVar2);
      puVar6 = auStack_1c;
      uVar4 = FUN_0042bd20(piVar2);
      FUN_0040ede8(0,0,uVar4,puVar6,uVar3);
      FUN_00403020(param_1,piVar2,auStack_1c);
    }
  }
  return cVar1;
}

