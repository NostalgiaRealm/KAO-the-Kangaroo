/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045d98c FUN_0045d98c
 * Signature and identifiers may be inferred. Body: 0045d98c-0045dba2
 * Decompiler message: 
 */

void FUN_0045d98c(int param_1,byte *param_2,int *param_3)

{
  int iVar1;
  char *pcVar2;
  int *piVar3;
  byte bVar4;
  byte *pbVar5;
  int iVar6;
  int iVar7;
  int local_52c;
  int local_528;
  int *piStack_520;
  byte *pbStack_51c;
  byte *pbStack_518;
  char local_514 [256];
  int aiStack_414 [258];
  
  if (*param_3 == 0) {
    iVar1 = (*(code *)**(undefined4 **)(param_1 + 4))(param_1,1,0x5d4);
    *param_3 = iVar1;
  }
  iVar1 = *param_3;
  iVar7 = 1;
  *(byte **)(iVar1 + 0xd0) = param_2;
  local_52c = 0;
  pbVar5 = param_2;
  do {
    pbVar5 = pbVar5 + 1;
    pcVar2 = local_514 + local_52c;
    for (local_528 = 1; local_528 <= (int)(uint)*pbVar5; local_528 = local_528 + 1) {
      *pcVar2 = (char)iVar7;
      local_52c = local_52c + 1;
      pcVar2 = pcVar2 + 1;
    }
    iVar7 = iVar7 + 1;
  } while (iVar7 < 0x11);
  iVar7 = 0;
  local_514[local_52c] = '\0';
  iVar6 = (int)local_514[0];
  local_52c = 0;
  while (local_514[local_52c] != '\0') {
    piVar3 = aiStack_414 + local_52c + 1;
    for (pcVar2 = local_514 + local_52c; iVar6 == *pcVar2; pcVar2 = pcVar2 + 1) {
      *piVar3 = iVar7;
      piVar3 = piVar3 + 1;
      local_52c = local_52c + 1;
      iVar7 = iVar7 + 1;
    }
    iVar7 = iVar7 * 2;
    iVar6 = iVar6 + 1;
  }
  iVar7 = 1;
  local_52c = 0;
  piVar3 = (int *)(iVar1 + 0x90);
  pbVar5 = param_2;
  do {
    pbVar5 = pbVar5 + 1;
    if (*pbVar5 == 0) {
      piVar3[-0x12] = -1;
    }
    else {
      *piVar3 = local_52c;
      piVar3[-0x23] = aiStack_414[local_52c + 1];
      local_52c = local_52c + (uint)*pbVar5;
      piVar3[-0x12] = aiStack_414[local_52c];
    }
    iVar7 = iVar7 + 1;
    piVar3 = piVar3 + 1;
  } while (iVar7 < 0x11);
  *(undefined4 *)(iVar1 + 0x88) = 0xfffff;
  FUN_004592ec();
  local_52c = 0;
  iVar7 = 1;
  pbStack_518 = param_2;
  do {
    pbStack_518 = pbStack_518 + 1;
    pbStack_51c = param_2 + local_52c + 0x11;
    piStack_520 = aiStack_414 + local_52c + 1;
    for (local_528 = 1; local_528 <= (int)(uint)*pbStack_518; local_528 = local_528 + 1) {
      bVar4 = 8 - (char)iVar7;
      iVar6 = *piStack_520 << (bVar4 & 0x1f);
      pbVar5 = (byte *)(iVar1 + 0x4d4 + iVar6);
      piVar3 = (int *)(iVar1 + 0xd4 + iVar6 * 4);
      for (iVar6 = 1 << (bVar4 & 0x1f); 0 < iVar6; iVar6 = iVar6 + -1) {
        *piVar3 = iVar7;
        piVar3 = piVar3 + 1;
        *pbVar5 = *pbStack_51c;
        pbVar5 = pbVar5 + 1;
      }
      piStack_520 = piStack_520 + 1;
      pbStack_51c = pbStack_51c + 1;
      local_52c = local_52c + 1;
    }
    iVar7 = iVar7 + 1;
  } while (iVar7 < 9);
  return;
}

