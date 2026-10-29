/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 10009a01 FUN_10009a01
 * Signature and identifiers may be inferred. Body: 10009a01-10009c95
 * Decompiler message: 
 */

void __cdecl FUN_10009a01(undefined2 *param_1,undefined2 *param_2,undefined2 *param_3)

{
  undefined2 *puVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  undefined2 uVar9;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint local_2c;
  ushort local_28;
  undefined2 *local_24;
  ushort local_20;
  uint local_18;
  int local_14;
  uint local_c;
  uint local_8;
  
  local_24 = param_3;
  local_18 = CONCAT22(local_18._2_2_,*param_1);
  local_20 = param_1[1];
  local_28 = param_1[2];
  local_2c = CONCAT22(local_2c._2_2_,param_1[3]);
  for (local_14 = 1; uVar9 = (undefined2)((uint)local_24 >> 0x10), 0 < local_14;
      local_14 = local_14 + -1) {
    uVar5 = FUN_10009c96(local_18,CONCAT22(uVar9,*local_24));
    sVar2 = local_24[1];
    uVar3 = local_24[2] + local_28;
    uVar6 = FUN_10009c96(local_2c,CONCAT22((short)((uint)(local_24 + 3) >> 0x10),local_24[3]));
    local_c = CONCAT22(local_c._2_2_,(ushort)uVar5 ^ uVar3);
    puVar1 = local_24 + 5;
    uVar7 = FUN_10009c96(local_c,CONCAT22((short)((uint)(local_24 + 4) >> 0x10),local_24[4]));
    local_8 = CONCAT22(local_8._2_2_,((ushort)uVar6 ^ sVar2 + local_20) + (short)uVar7);
    local_24 = local_24 + 6;
    uVar8 = FUN_10009c96(local_8,CONCAT22((short)((uint)puVar1 >> 0x10),*puVar1));
    uVar4 = (ushort)uVar8;
    local_8 = CONCAT22(local_8._2_2_,uVar4);
    local_28 = uVar4 + (short)uVar7;
    local_18 = CONCAT22(local_18._2_2_,(ushort)uVar5 ^ uVar4);
    local_2c = CONCAT22(local_2c._2_2_,local_28 ^ (ushort)uVar6);
    local_28 = local_28 ^ sVar2 + local_20;
    local_c = CONCAT22(local_c._2_2_,local_28);
    local_20 = uVar4 ^ uVar3;
  }
  uVar5 = FUN_10009c96(local_18,CONCAT22(uVar9,*local_24));
  *param_2 = (short)uVar5;
  param_2[1] = local_24[1] + local_28;
  param_2[2] = local_24[2] + local_20;
  uVar5 = FUN_10009c96(local_2c,CONCAT22((short)((uint)(local_24 + 3) >> 0x10),local_24[3]));
  param_2[3] = (short)uVar5;
  return;
}

