/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045af9c FUN_0045af9c
 * Signature and identifiers may be inferred. Body: 0045af9c-0045b07d
 * Decompiler message: 
 */

int FUN_0045af9c(int *param_1,int param_2,int param_3,uint param_4)

{
  int iVar1;
  undefined4 *puVar2;
  int *piVar3;
  uint uVar4;
  uint local_1c;
  uint local_18;
  
  iVar1 = param_1[1];
  local_18 = (uint)(0x3b9ac9f4 / (ulonglong)(uint)(param_3 << 7));
  if (local_18 == 0) {
    *(undefined4 *)(*param_1 + 0x14) = 0x45;
    (**(code **)*param_1)();
  }
  if ((int)param_4 <= (int)local_18) {
    local_18 = param_4;
  }
  *(uint *)(iVar1 + 0x4c) = local_18;
  iVar1 = FUN_0045acf8(param_1,param_2,param_4 << 2);
  local_1c = 0;
  if (param_4 != 0) {
    do {
      if (param_4 - local_1c <= local_18) {
        local_18 = param_4 - local_1c;
      }
      puVar2 = FUN_0045ae28(param_1,param_2,local_18 * param_3 * 0x80);
      piVar3 = (int *)(iVar1 + local_1c * 4);
      for (uVar4 = local_18; uVar4 != 0; uVar4 = uVar4 - 1) {
        *piVar3 = (int)puVar2;
        local_1c = local_1c + 1;
        piVar3 = piVar3 + 1;
        puVar2 = puVar2 + param_3 * 0x20;
      }
    } while (local_1c < param_4);
  }
  return iVar1;
}

