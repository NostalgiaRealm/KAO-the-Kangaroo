/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00402e50 FUN_00402e50
 * Signature and identifiers may be inferred. Body: 00402e50-00402ea5
 * Decompiler message: 
 */

/* WARNING: Removing unreachable block (ram,0x00402e85) */
/* WARNING: Removing unreachable block (ram,0x00402e8b) */
/* WARNING: Removing unreachable block (ram,0x00402e92) */
/* WARNING: Removing unreachable block (ram,0x00402e98) */
/* WARNING: Removing unreachable block (ram,0x00402e9e) */

void FUN_00402e50(int param_1,int *param_2)

{
  uint uVar1;
  uint uVar2;
  
  *param_2 = param_1;
  uVar2 = *(uint *)(param_1 + -0x28);
  uVar1 = uVar2 >> 2;
  while( true ) {
    param_2 = param_2 + 1;
    uVar1 = uVar1 - 1;
    if (uVar1 == 0) break;
    *param_2 = 0;
  }
  for (uVar2 = uVar2 & 3; uVar2 != 0; uVar2 = uVar2 - 1) {
    *(undefined1 *)param_2 = 0;
    param_2 = (int *)((int)param_2 + 1);
  }
  for (; *(int **)(param_1 + -0x24) != (int *)0x0; param_1 = **(int **)(param_1 + -0x24)) {
  }
  return;
}

