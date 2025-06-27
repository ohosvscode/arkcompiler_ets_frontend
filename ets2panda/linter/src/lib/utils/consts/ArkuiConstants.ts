/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

export const DOUBLE_DOLLAR_IDENTIFIER = '$$';
export const THIS_IDENTIFIER = 'this';
export const ATTRIBUTE_SUFFIX = 'Attribute';
export const INSTANCE_IDENTIFIER = 'instance';
export const COMMON_METHOD_IDENTIFIER = 'CommonMethod';
export const APPLY_STYLES_IDENTIFIER = 'applyStyles';
export const STATE_STYLES = 'stateStyles';
export const ARKUI_PACKAGE_NAME = '@kit.ArkUI';
export const VALUE_IDENTIFIER = 'value';
export const INDENT_STEP = 2;
export const MAKE_OBSERVED = 'makeObserved';
export const ARKUI_STATE_MANAGEMENT = '@ohos.arkui.StateManagement';
export const NEW_PROP_DECORATOR_SUFFIX = 'Ref';

export enum CustomDecoratorName {
  Extend = 'Extend',
  LocalBuilder = 'LocalBuilder',
  Styles = 'Styles',
  AnimatableExtend = 'AnimatableExtend',
  Memo = 'Memo',
  Observed = 'Observed',
  CustomLayout = 'CustomLayout',
  CustomStyles = 'CustomStyles'
}

export enum StorageTypeName {
  LocalStorage = 'LocalStorage',
  AppStorage = 'AppStorage'
}

export enum PropDecoratorName {
  Prop = 'Prop',
  StorageProp = 'StorageProp',
  LocalStorageProp = 'LocalStorageProp'
}

export enum PropFunctionName {
  Prop = 'prop',
  SetAndProp = 'setAndProp'
}

export const observedDecoratorName: Set<string> = new Set([
  'State',
  'Prop',
  'Link',
  'Provide',
  'Consume',
  'LocalStorageProp',
  'LocalStorageLink',
  'StorageProp',
  'StorageLink',
  'Track'
]);

export const skipImportDecoratorName: Set<string> = new Set([
  'Extend',
  'Styles',
  'Sendable',
  'Concurrent',
  'LocalBuilder',
  'Prop',
  'StorageProp',
  'LocalStorageProp'
]);

export const sdkFileName: Set<string> = new Set([
  'ability_component.d.ts',
  'action_sheet.d.ts',
  'alert_dialog.d.ts',
  'alphabet_indexer.d.ts',
  'animator.d.ts',
  'badge.d.ts',
  'blank.d.ts',
  'button.d.ts',
  'calendar.d.ts',
  'calendar_picker.d.ts',
  'canvas.d.ts',
  'checkbox.d.ts',
  'checkboxgroup.d.ts',
  'circle.d.ts',
  'column.d.ts',
  'column_split.d.ts',
  'common.d.ts',
  'common_ts_ets_api.d.ts',
  'component3d.d.ts',
  'container_span.d.ts',
  'content_slot.d.ts',
  'context_menu.d.ts',
  'counter.d.ts',
  'custom_dialog_controller.d.ts',
  'data_panel.d.ts',
  'date_picker.d.ts',
  'divider.d.ts',
  'effect_component.d.ts',
  'ellipse.d.ts',
  'embedded_component.d.ts',
  'enums.d.ts',
  'flex.d.ts',
  'flow_item.d.ts',
  'focus.d.ts',
  'folder_stack.d.ts',
  'for_each.d.ts',
  'form_component.d.ts',
  'form_link.d.ts',
  'gauge.d.ts',
  'gesture.d.ts',
  'grid.d.ts',
  'gridItem.d.ts',
  'grid_col.d.ts',
  'grid_container.d.ts',
  'grid_row.d.ts',
  'hyperlink.d.ts',
  'image.d.ts',
  'image_animator.d.ts',
  'image_common.d.ts',
  'image_span.d.ts',
  'index-full.d.ts',
  'indicatorcomponent.d.ts',
  'inspector.d.ts',
  'isolated_component.d.ts',
  'lazy_for_each.d.ts',
  'lazy_grid_layout.d.ts',
  'line.d.ts',
  'list.d.ts',
  'list_item.d.ts',
  'list_item_group.d.ts',
  'loading_progress.d.ts',
  'marquee.d.ts',
  'matrix2d.d.ts',
  'media_cached_image.d.ts',
  'menu.d.ts',
  'menu_item.d.ts',
  'menu_item_group.d.ts',
  'nav_destination.d.ts',
  'nav_router.d.ts',
  'navigation.d.ts',
  'navigator.d.ts',
  'node_container.d.ts',
  'page_transition.d.ts',
  'panel.d.ts',
  'particle.d.ts',
  'paste_button.d.ts',
  'path.d.ts',
  'pattern_lock.d.ts',
  'plugin_component.d.ts',
  'polygon.d.ts',
  'polyline.d.ts',
  'progress.d.ts',
  'qrcode.d.ts',
  'radio.d.ts',
  'rating.d.ts',
  'rect.d.ts',
  'refresh.d.ts',
  'relative_container.d.ts',
  'remote_window.d.ts',
  'repeat.d.ts',
  'rich_editor.d.ts',
  'rich_text.d.ts',
  'root_scene.d.ts',
  'row.d.ts',
  'row_split.d.ts',
  'save_button.d.ts',
  'screen.d.ts',
  'scroll.d.ts',
  'scroll_bar.d.ts',
  'search.d.ts',
  'security_component.d.ts',
  'select.d.ts',
  'shape.d.ts',
  'sidebar.d.ts',
  'slider.d.ts',
  'span.d.ts',
  'stack.d.ts',
  'state_management.d.ts',
  'stepper.d.ts',
  'stepper_item.d.ts',
  'styled_string.d.ts',
  'swiper.d.ts',
  'symbol_span.d.ts',
  'symbolglyph.d.ts',
  'tab_content.d.ts',
  'tabs.d.ts',
  'text.d.ts',
  'text_area.d.ts',
  'text_clock.d.ts',
  'text_common.d.ts',
  'text_input.d.ts',
  'text_picker.d.ts',
  'text_timer.d.ts',
  'time_picker.d.ts',
  'toggle.d.ts',
  'toolbar.d.ts',
  'ui_extension_component.d.ts',
  'units.d.ts',
  'video.d.ts',
  'water_flow.d.ts',
  'web.d.ts',
  'window_scene.d.ts',
  'with_theme.d.ts',
  'xcomponent.d.ts',
  'rawFileDescriptor.d.ts',
  'resource.d.ts',
  'global.d.ts'
]);

export const customLayoutFunctionName: Set<string> = new Set(['onMeasureSize', 'onPlaceChildren']);

export const ENTRY_DECORATOR_NAME = 'Entry';
export const ENTRY_STORAGE_PROPERITY = 'storage';
export const LOCAL_STORAGE_TYPE_NAME = 'LocalStorage';
export const GET_LOCAL_STORAGE_FUNC_NAME = '__get_local_storage__';

export const PROVIDE_DECORATOR_NAME = 'Provide';
export const PROVIDE_ALIAS_PROPERTY_NAME = 'alias';
export const PROVIDE_ALLOW_OVERRIDE_PROPERTY_NAME = 'allowOverride';
