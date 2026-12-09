/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046b2e0 FUN_0046b2e0
 * Signature and identifiers may be inferred. Body: 0046b2e0-0046b39d
 * Decompiler message: 
 */

void FUN_0046b2e0(int *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  bool bVar6;
  int local_24;
  int local_20 [4];
  
  iVar1 = *(int *)((int)param_1 + 0x161);
  FUN_0046ac14(iVar1);
  bVar6 = *(int *)((int)param_1 + 0x131) != 0;
  FUN_004592ec();
  local_24 = 0;
  piVar4 = (int *)((int)param_1 + 0xed);
  do {
    if (*(int *)((int)param_1 + 0xe9) <= local_24) {
      return;
    }
    if (bVar6) {
      iVar3 = *(int *)(*piVar4 + 0x18);
LAB_0046b345:
      if (local_20[iVar3] == 0) {
        if (bVar6) {
          iVar2 = iVar3 + 0x18;
        }
        else {
          iVar2 = iVar3 + 0x14;
        }
        piVar5 = param_1 + iVar2;
        if (*piVar5 == 0) {
          iVar2 = FUN_00466224((int)param_1);
          *piVar5 = iVar2;
        }
        FUN_0046c5e4(param_1,*piVar5,*(int **)(iVar1 + 0x5c + iVar3 * 4));
        local_20[iVar3] = 1;
      }
    }
    else if (*(int *)((int)param_1 + 0x139) == 0) {
      iVar3 = *(int *)(*piVar4 + 0x14);
      goto LAB_0046b345;
    }
    local_24 = local_24 + 1;
    piVar4 = piVar4 + 1;
  } while( true );
}

