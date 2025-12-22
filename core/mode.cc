export module mode;

/**
 * The modes supported for the text editor.
 */
export enum class Mode {
    NORMAL,
    INSERT,
    REPLACE,
    COMMAND,
    SEARCH_FORWARD,
    SEARCH_BACKWARD
};
