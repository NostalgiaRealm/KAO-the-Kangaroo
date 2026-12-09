/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00453a80 gap_routine_00453a80
 * Signature and identifiers may be inferred. Body: 00453a80-00453aa2
 * Decompiler message: 
 */

void gap_routine_00453a80(char *param_1,int param_2,int param_3)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  int unaff_EBP;
  int unaff_ESI;
  
  cVar1 = (char)param_1;
  *param_1 = *param_1 + cVar1;
  *param_1 = *param_1 + cVar1;
  *param_1 = *param_1;
  param_1[0x4208000d] = param_1[0x4208000d] + cVar1;
  iVar2 = *(int *)(param_3 + 0x4d + unaff_EBP * 2) * -0x439a9b91;
  piVar3 = (int *)CONCAT22((short)((uint)iVar2 >> 0x10),
                           CONCAT11((char)((uint)iVar2 >> 8) + (char)((uint)(param_2 + 1) >> 8),
                                    (char)iVar2));
  *piVar3 = *piVar3 + (int)piVar3;
                    /* WARNING: Could not recover jumptable at 0x00453a9c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(unaff_ESI + 0x10042 + (int)piVar3 * 2))(piVar3,param_2 + 1);
  return;
}

