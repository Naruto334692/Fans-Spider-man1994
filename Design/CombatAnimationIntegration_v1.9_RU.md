# Web City Chronicles v1.9 — маршрутизация боевых анимаций

## Состав
- UHeroCombatAnimationComponent подписывается на события UHeroCombatComponent в BeginPlay и снимает подписки в EndPlay.
- В HeroCombatComponent добавлен RegisterHeroHitAgainst(Target): используйте его только после подтверждённого попадания. Он сохраняет прежнюю логику комбо и отдельно сообщает, какой актор должен проиграть реакцию на удар.
- Переносимый CombatPresentationPolicy определяет, какие анимационные сигналы относятся к герою и какие — к цели. Portable и Unreal Private исходники совпадают побайтно.
- OnCombatPresentationCue передаёт событие, номер комбо, цель, рекомендованную длительность и приоритет для HUD/Blueprint.

## Настройка в Unreal Editor
1. Добавьте на Blueprint героя компоненты HeroCombatComponent и HeroCombatAnimationComponent.
2. Назначьте ComboStepMontages (первый и второй удар), FinisherMontage, CounterReadyMontage, CounterAttackMontage и WebTakedownMontage.
3. Назначьте реакции цели: HitReactMontage, CounterVictimReactMontage, WebSnareMontage, StunMontage и WebTakedownVictimMontage.
4. Убедитесь, что у героя и целей есть SkeletalMeshComponent с настроенным AnimInstance/AnimBP и совместимым Skeleton для назначенных Montage.
5. В обработчике подтверждённой трассировки/коллизии вызовите RegisterHeroHitAgainst(HitActor). Не вызывайте его просто по нажатию кнопки, иначе попадание будет засчитываться без контакта.
6. При успешном уклонении вызывайте RegisterSuccessfulDodge, а при ответе — TryBeginCounterAttack(Target).
7. Для паутины, оглушения и добивания используйте ApplyWebSnare, ApplyStun и TryBeginWebTakedown. Анимационный компонент автоматически получает соответствующие события.
8. Подключите OnCombatPresentationCue к HUD: счётчик комбо, индикатор контратаки, сообщение о добивании и короткие реакции.

## Управление перебиванием Montage
bStopCurrentMontageBeforePlay по умолчанию выключен, чтобы компонент не прерывал без необходимости другие действия AnimBP. Включайте его только после проверки slot/group и root motion. Отсутствующий Montage или цель без SkeletalMesh не приводит к сбою: HUD-событие всё равно передаётся.

## Ограничения этапа
Патч не содержит готовых AnimMontage, Skeleton или AnimBlueprint. Ассеты нужно назначить в Editor. Из-за отсутствия полного .uproject, Target.cs и Build.cs Unreal UHT/UBT/PIE и реальное воспроизведение Montage не проверялись.
