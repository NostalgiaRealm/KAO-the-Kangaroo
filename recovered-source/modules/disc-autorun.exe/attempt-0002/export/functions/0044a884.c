/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044a884 FUN_0044a884
 * Signature and identifiers may be inferred. Body: 0044a884-0044a8c2
 * Decompiler message: 
 */

void FUN_0044a884(int param_1,char param_2)

{
  int iVar1;
  undefined3 in_register_00000009;
  
  if (param_2 != *(char *)(param_1 + 0x78)) {
    *(char *)(param_1 + 0x78) = param_2;
    if (param_2 == '\0') {
      FUN_00402e44(*(int **)(param_1 + 0x74));
      *(undefined4 *)(param_1 + 0x74) = 0;
    }
    else {
      iVar1 = (**(code **)(PTR_PTR_0047b91c + 0x2c))
                        (PTR_PTR_0047b91c,CONCAT31(in_register_00000009,1),param_1);
      *(int *)(param_1 + 0x74) = iVar1;
      FUN_0042c448(iVar1,*(int *)(param_1 + 0x4c));
    }
  }
  return;
}

