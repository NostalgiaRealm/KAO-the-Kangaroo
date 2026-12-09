/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004abaf0 reviewed_ilt_target_004abaf0
 * Signature and identifiers may be inferred. Body: 004abaf0-004abbaa
 * Decompiler message: 
 */

void reviewed_ilt_target_004abaf0(float *param_1,float *param_2,int param_3,int param_4)

{
  float fVar1;
  float *pfVar2;
  
  if (param_4 != 0) {
    pfVar2 = (float *)(param_3 + 0xc);
    do {
      if (pfVar2[-2] <= *param_1) {
        fVar1 = pfVar2[-2];
      }
      else {
        fVar1 = *param_1;
      }
      *param_1 = fVar1;
      if (pfVar2[-1] <= param_1[1]) {
        fVar1 = pfVar2[-1];
      }
      else {
        fVar1 = param_1[1];
      }
      param_1[1] = fVar1;
      if (*pfVar2 <= param_1[2]) {
        fVar1 = *pfVar2;
      }
      else {
        fVar1 = param_1[2];
      }
      param_1[2] = fVar1;
      if (*param_2 <= pfVar2[1]) {
        fVar1 = pfVar2[1];
      }
      else {
        fVar1 = *param_2;
      }
      *param_2 = fVar1;
      if (param_2[1] <= pfVar2[2]) {
        fVar1 = pfVar2[2];
      }
      else {
        fVar1 = param_2[1];
      }
      param_2[1] = fVar1;
      if (param_2[2] <= pfVar2[3]) {
        fVar1 = pfVar2[3];
      }
      else {
        fVar1 = param_2[2];
      }
      param_2[2] = fVar1;
      pfVar2 = pfVar2 + 0x80;
      param_4 = param_4 + -1;
    } while (param_4 != 0);
  }
  return;
}

