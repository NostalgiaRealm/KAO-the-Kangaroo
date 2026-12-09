/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0045d350 reviewed_ilt_target_0045d350
 * Signature and identifiers may be inferred. Body: 0045d350-0045d3d1
 * Decompiler message: 
 */

bool reviewed_ilt_target_0045d350(float *param_1,ushort param_2,float *param_3,ushort param_4)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  
  fpatan(-((float10)param_3[2] - (float10)param_1[2]),(float10)*param_3 - (float10)*param_1);
  uVar1 = __ftol();
  uVar2 = (uint)uVar1;
  uVar3 = (uint)param_2;
  if (uVar2 < uVar3) {
    uVar3 = uVar3 - uVar2;
    if (0x8000 < uVar3) {
      return (ushort)(uVar1 - param_2) <= param_4;
    }
  }
  else {
    uVar3 = uVar2 - uVar3;
    if (0x8000 < uVar3) {
      return (ushort)(param_2 - uVar1) <= param_4;
    }
  }
  return (ushort)uVar3 <= param_4;
}

