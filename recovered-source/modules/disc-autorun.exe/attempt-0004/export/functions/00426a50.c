/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00426a50 FUN_00426a50
 * Signature and identifiers may be inferred. Body: 00426a50-00426a97
 * Decompiler message: 
 */

void FUN_00426a50(int *param_1,int *param_2,char param_3)

{
  char cVar1;
  undefined4 uVar2;
  
  FUN_00432e50(param_1,param_2,param_3);
  uVar2 = FUN_00402fbc(param_2,(int)&PTR_reviewed_launcher_0043756c_00436db4);
  if ((char)uVar2 != '\0') {
    if ((param_3 != '\0') && (cVar1 = (**(code **)(*param_1 + 0xb4))(), cVar1 != '\0')) {
      return;
    }
    (**(code **)(*param_1 + 0xb8))(param_1,(char)param_2[0x16]);
  }
  return;
}

