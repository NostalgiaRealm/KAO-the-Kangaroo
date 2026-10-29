/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045dba4 FUN_0045dba4
 * Signature and identifiers may be inferred. Body: 0045dba4-0045dcb0
 * Decompiler message: 
 */

undefined4 FUN_0045dba4(undefined4 *param_1,uint param_2,int param_3,int param_4)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  byte *pbVar4;
  int local_10;
  
  pbVar4 = (byte *)*param_1;
  local_10 = param_1[1];
  for (; param_3 < 0x19; param_3 = param_3 + 8) {
    if (param_1[2] == 0) {
      if (local_10 == 0) {
        iVar2 = (**(code **)(*(int *)(param_1[5] + 0x14) + 0xc))();
        if (iVar2 == 0) {
          return 0;
        }
        pbVar4 = (byte *)**(undefined4 **)(param_1[5] + 0x14);
        local_10 = (*(undefined4 **)(param_1[5] + 0x14))[1];
      }
      local_10 = local_10 + -1;
      uVar3 = (uint)*pbVar4;
      pbVar4 = pbVar4 + 1;
      if (uVar3 == 0xff) {
        do {
          if (local_10 == 0) {
            iVar2 = (**(code **)(*(int *)(param_1[5] + 0x14) + 0xc))();
            if (iVar2 == 0) {
              return 0;
            }
            pbVar4 = (byte *)**(undefined4 **)(param_1[5] + 0x14);
            local_10 = (*(undefined4 **)(param_1[5] + 0x14))[1];
          }
          local_10 = local_10 + -1;
          uVar3 = (uint)*pbVar4;
          pbVar4 = pbVar4 + 1;
        } while (uVar3 == 0xff);
        if (uVar3 != 0) {
          param_1[2] = uVar3;
          goto LAB_0045dc48;
        }
        uVar3 = 0xff;
      }
    }
    else {
LAB_0045dc48:
      if (param_4 <= param_3) break;
      if (*(int *)param_1[6] == 0) {
        piVar1 = (int *)param_1[5];
        *(undefined4 *)(*piVar1 + 0x14) = 0x71;
        (**(code **)(*piVar1 + 4))(piVar1,0xffffffff);
        *(undefined4 *)param_1[6] = 1;
      }
      uVar3 = 0;
    }
    param_2 = uVar3 | param_2 << 8;
  }
  *param_1 = pbVar4;
  param_1[1] = local_10;
  param_1[3] = param_2;
  param_1[4] = param_3;
  return 1;
}

