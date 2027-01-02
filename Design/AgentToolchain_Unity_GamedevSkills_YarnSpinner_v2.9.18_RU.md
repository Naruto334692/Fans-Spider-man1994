# Unity NPC / agent tools / GameDev Skills / Yarn Spinner — v2.9.18

Дата фиксации зависимостей: 2 января 2027 года.

## Решение по движку

WEB CITY CHRONICLES остаётся проектом **Godot 4.8**. Unity-пакеты, `GameObject`, `NavMeshAgent`, `Animator` и `ScriptableObject` нельзя подключить к Godot runtime как готовые компоненты. Unity-инструменты сохраняются только как отдельная среда и справочник, без второго игрового runtime в основном проекте.

## 1. Unity NPC и Unity Agent Plugin

Официальный репозиторий Unity Agent Plugin:
https://github.com/Unity-Technologies/unity-agent-plugin

На проверенном upstream commit:
`c2eab5cfcc8a55234e43e3d7935742c1e4032710`
версия manifest: `0.1.12-beta`.

Это **плагин для coding agents, а не Unity Asset Store package и не NPC runtime**. Он даёт агенту Unity-навыки и документацию. Требование официальной документации — Unity 6.0 или новее. Codex входит в список поддерживаемых агентов.

Для отдельного Unity 6 sandbox можно установить:

```powershell
codex plugin marketplace add Unity-Technologies/unity-agent-plugin
codex plugin add unity@unity-agent-plugin
```

Unity Plugin содержит навигационный навык `initialize-ai-navigation`: он описывает NavMeshSurface, NavMeshAgent, NavMeshObstacle и NavMeshLink. Такой навык нельзя применять к GDScript. В WEB CITY CHRONICLES соответствующие роли выполняют Godot `NavigationRegion3D`, `NavigationAgent3D` и `NavigationObstacle3D`.

**Что остаётся в основном проекте:** Godot NPC из v2.9.17. Unity sandbox в этот репозиторий не создавался; Unity Editor, Unity CLI и Unity NavMesh не запускались.

## 2. GameDev Skills для Codex/T3 Code

Источник:
https://github.com/gamedev-skills/awesome-gamedev-agent-skills

Зафиксированный upstream commit на дату проверки:
`1963ef1e45628f2e7ade9acf23ef5f2cb09c0c74`.

Каталог содержит 82 навыка для 12 движков/направлений, включая Godot, Unity, Unreal и общие дисциплины. Router определяет движок по файлам проекта. Для текущего репозитория `project.godot` означает Godot; router должен оставить Godot 4.8, а не переключать игру на Unity.

Установка в корне клона проекта:

```powershell
npx skills add gamedev-skills/awesome-gamedev-agent-skills -y
```

После установки откройте новый сеанс Codex/T3 Code. Корневой `AGENTS.md` уже содержит обязательное правило: перед каждой игровой задачей читать `router` и выбирать нужный Godot skill. В Codex router можно явно запросить через `$router`.

Рекомендуемые навыки для следующих задач: `godot-gdscript`, `godot-nodes-scenes`, `godot-3d-essentials`, `godot-physics`, `godot-animation`, `godot-resources` и `godot-gdscript-headless-testing`. Router должен выбирать конкретный навык по задаче, а не загружать всё сразу.

## 3. Yarn Spinner for Godot (GDScript)

Официальный репозиторий:
https://github.com/YarnSpinnerTool/YarnSpinner-Godot-GDScript

Закреплённый upstream commit:
`a89f451983ba4087432a3ac30548c0704c31997a`.
В этом commit manifest add-on сообщает версию Yarn Spinner **3.3.2**. На Linux x86_64 и Windows x64 проект собирает официальный NativeAOT-компилятор из исходников Yarn Spinner; CLI NuGet не используем, так как пакет 3.3.3 на проверке сообщал внутреннюю версию 3.3.2, а importer требует ysc 3.3.4+. Минимум add-on — Godot 4.6+, поэтому Godot 4.8 попадает в заявленный диапазон. Runtime написан на GDScript, .NET Godot не требуется.

### Установка на Windows

В корне проекта:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\Tools\Install-YarnSpinnerGodot.ps1
```

Установщик:
- получает исходники Yarn Spinner и Godot add-on по закреплённым commit;
- собирает `ysc-native-windows-x64.exe` через официальный `native/build.sh windows` и NativeAOT;
- копирует только `addons/yarn_spinner` в основной проект;
- копирует upstream `LICENSE.md` в `licenses/`;
- требует Git for Windows (Git Bash), .NET 10 SDK и Visual Studio 2022 Build Tools с workload **Desktop development with C++** и Windows SDK для NativeAOT сборки;
- не копирует тесты, README, примеры или весь upstream-репозиторий;
- не заменяет существующий add-on без явного параметра `-Force`.

После установки перезапустите редактор Godot. Плагин включён в `project.godot`, путь должен быть `res://addons/yarn_spinner/plugin.cfg`.

### Первый диалог NPC

Добавлено:
- `dialogue/Civilians/CivilianFirstMeeting.yarnproject` — Yarn project, базовый язык ru.
- `dialogue/Civilians/CivilianFirstMeeting.yarn` — разветвлённое приветствие, выбор вопроса о набережной/районе и переменные разговора.
- `scenes/dialogue/civilian_dialogue_preview.tscn` — отдельная сцена с NPC и presenters Yarn Spinner.
- `scripts/dialogue/civilian_dialogue_preview.gd` — запуск node `Start` и подключение presenters.
- `scripts/npc/civilian_npc_controller.gd` — команда `_yarn_command_gesture`, которую Yarn вызывает как `<<gesture CivilianNPC wave>>`.

Для реального Crayon GLB у профиля NPC есть имя клипа `Wave`. Если такого клипа нет, greybox preview анимирует руку процедурно. Это не заменяет финальную анимацию импортированного рига.

Чтобы открыть демонстрацию: сначала установите add-on, затем в Godot выберите `scenes/dialogue/civilian_dialogue_preview.tscn` и запустите текущую сцену клавишей F6. Это отдельный preview, он не меняет главную сцену игры.

### Лицензия Yarn Spinner

Godot GDScript add-on использует **Yarn Spinner Public Licence (YSPL)**. Лицензия разрешает коммерческую игру/продукт с встраиваемым Yarn Spinner, но требует сохранить лицензию и copyright notice, а также разместить кредит Yarn Spinner в месте, видимом конечным пользователям (например, экран титров/благодарностей). Нельзя распространять неизменённый Yarn Spinner как самостоятельный продукт. Условия также ограничивают передачу исходников/документации Yarn Spinner для обучения AI; при использовании AI coding tools нужно следовать разделу 3.3 YSPL и не передавать их материалы для обучения.

Лицензия устанавливается вместе с add-on в `licenses/YarnSpinner-Godot-GDScript-LICENSE.md`. Перед коммерческой публикацией следует проверить полный текст лицензии из закреплённого upstream commit.

## 4. GitHub CI

Workflow `.github/workflows/godot-npc-validation.yml` временно получает Yarn Spinner из официального репозитория на закреплённом commit, копирует add-on в runner и выполняет headless import Godot 4.8. Затем тестирует:
- профиль NPC;
- импорт обеих NPC preview-сцен;
- импорт и компиляцию Yarn project с непустым `compiled_program` и наличием node `Start`;
- runtime dispatch команды `gesture` к выбранному NPC через явную `DialogueRunner.add_command()` привязку; Yarn-команда имеет форму `<<gesture wave>>`;
- загрузку диалоговой preview-сцены.

Сам Yarn Spinner source не хранится в этом игровом GitHub-репозитории. CI временно клонирует Yarn Spinner compiler source и Godot add-on за пределы папки проекта, собирает `ysc-native-linux-x64` из закреплённых исходников с .NET 10, затем копирует add-on + compiler + LICENSE в runner.

## 5. Границы текущего этапа

- Unity Agent Plugin не устанавливался в пользовательский Codex и не использовался для создания runtime кода.
- GameDev Skills не устанавливались на пользовательский компьютер; в проект добавлен `AGENTS.md` для router после установки коллекции.
- Yarn Spinner add-on не скопирован в GitHub branch; он устанавливается закреплённым скриптом на рабочем ПК и временно в GitHub Actions.
- GitHub Actions подтвердил headless импорт и компиляцию Yarn на Linux; отдельный runtime dispatch test проверяет выполнение instance command. Визуальный просмотр preview сцены и проверка установщика на пользовательской Windows пока не выполнены.
- Не заявляются готовый Unity NPC, Unity sandbox, финальный 3D человек, локализация всего игрового сценария или озвучка.

## Официальные источники

- Unity Agent Plugin: https://github.com/Unity-Technologies/unity-agent-plugin
- Unity Agent Plugin docs: https://docs.unity.com/en-us/ai/unity-plugin/about-unity-plugin
- GameDev Skills: https://github.com/gamedev-skills/awesome-gamedev-agent-skills
- Yarn Spinner Godot: https://github.com/YarnSpinnerTool/YarnSpinner-Godot-GDScript
- Yarn Spinner Godot install: https://www.yarnspinner.dev/docs/godot/gdscript/01-installation/
- Yarn Spinner license: https://www.yarnspinner.dev/license/


### Runtime command ordering fix

The dialogue preview now starts Yarn with `call_deferred("_start_dialogue")`. This is deliberate: `YarnDialogueRunner._ready()` schedules instance-command discovery with `call_deferred`; the parent preview must not start the Yarn node before that scan has registered `CivilianNPC`'s `_yarn_command_gesture` method. The preview explicitly binds `gesture` to the active NPC with `DialogueRunner.add_command()`, so the command does not depend on global script auto-discovery. Yarn calls `<<gesture wave>>`, and the bound NPC method receives the string `wave`.


### Explicit NPC command binding
The preview resolves `NPCWorld/CivilianNPC` and binds the Yarn command `gesture` directly to that instance's `play_dialogue_gesture` method. This is the intended runtime model for conversations: the dialogue runner binds commands to the current speaker NPC, rather than relying on node-name auto-discovery across an arbitrary scene tree.


## CI verification for the Yarn/NPC dialogue path

GitHub Actions run **53312312139** completed with conclusion `success` on Godot 4.8. Confirmed steps:
- Linux NativeAOT Yarn compiler built from the pinned upstream sources.
- Godot 4.8 headless project import and Yarn project compilation completed.
- NPC/dialogue resource tests: **12/12 PASS**, including non-empty compiled program and `Start` node.
- Yarn runtime command integration: **3/3 PASS**, including the `gesture wave` command reaching the active civilian NPC through an explicit callable binding.

Run: https://github.com/Naruto334692/Fans-Spider-man1994/actions/runs/53312312139

The headless log contains one Dummy Renderer RID allocation leak at process shutdown; GitHub Actions still reports the job as successful. This is not a visual Editor or GPU validation. The Windows installer, real Crayon model, and on-device/editor playback still require separate checks.
