/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00447698 reviewed_launcher_00447698
 * Signature and identifiers may be inferred. Body: 00447698-004476fe
 * Decompiler message: 
 */

void reviewed_launcher_00447698(int *param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  if (((*(byte *)(param_1 + 8) & 0x10) == 0) && ((char)param_1[0x5a] != '\0')) {
    (**(code **)(*param_1 + 0x70))();
    if (param_1[0x8c] != 0) {
      iVar1 = FUN_0043c948(*(int *)(param_1[0x8c] + 0x28));
      if (-1 < iVar1 + -1) {
        iVar3 = 0;
        do {
          piVar2 = (int *)FUN_0043c958(*(int *)(param_1[0x8c] + 0x28),iVar3);
          if (*(char *)((int)piVar2 + 0x32) != '\0') {
            (**(code **)(*piVar2 + 0x3c))();
          }
          iVar3 = iVar3 + 1;
          iVar1 = iVar1 + -1;
        } while (iVar1 != 0);
      }
    }
    FUN_00447628((int)param_1);
  }
  return;
}

