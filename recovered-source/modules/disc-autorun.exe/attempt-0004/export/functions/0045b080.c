/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045b080 FUN_0045b080
 * Signature and identifiers may be inferred. Body: 0045b080-0045b0e7
 * Decompiler message: 
 */

void FUN_0045b080(int *param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
                 undefined4 param_6)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  
  iVar1 = param_1[1];
  if (param_2 != 1) {
    iVar2 = *param_1;
    *(undefined4 *)(iVar2 + 0x14) = 0xc;
    *(int *)(iVar2 + 0x18) = param_2;
    (**(code **)*param_1)();
  }
  puVar3 = (undefined4 *)FUN_0045acf8(param_1,param_2,0x80);
  *puVar3 = 0;
  puVar3[1] = param_5;
  puVar3[2] = param_6;
  puVar3[3] = param_4;
  puVar3[8] = param_3;
  puVar3[10] = 0;
  puVar3[0xb] = *(undefined4 *)(iVar1 + 0x40);
  *(undefined4 **)(iVar1 + 0x40) = puVar3;
  return;
}

