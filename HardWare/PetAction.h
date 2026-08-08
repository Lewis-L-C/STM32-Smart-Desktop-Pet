#ifndef __PET_ACTION_
#define __PET_ACTION

void Action_relaxed_getdowm(void);  // 放松趴下
void Action_upright(void);          // 直立姿势
void Action_getdowm(void);          // 趴下姿势
void Action_sit(void);              // 坐下姿势
void Action_Swing(void);            // 摇摆动作
void Action_advance(void);          // 前进移动
void Action_back(void);             // 后退移动
void Action_Lrotation(void);        // 左旋转
void Action_Rrotation(void);        // 右旋转
void Action_SwingTail(void);        // 摇尾巴
void Action_JumpD(void);            // 向后跳跃
void Action_JumpU(void);            // 向前跳跃
void Action_upright2(void);         // 动作辅助（辅助直立）
void Action_Hello(void);            // 打招呼动作
void Action_stretch(void);          // 伸懒腰
void Action_Lstretch(void);         // 后腿拉伸
void Action_Push_Allup(void);
void Action_Push_Halfup(void);
void Action_Stomp_Forceful(void);
void Action_Push_HalfHalfup(void);

#endif
