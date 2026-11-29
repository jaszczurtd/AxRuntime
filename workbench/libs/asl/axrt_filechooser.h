/*
 * Private interface shared with the file requester in the AxRuntime fork.
 * Pass the callback with AXRT_ASL_FILE_CHOOSER on an AslRequest call.
 * It returns -1 for ASL fallback, 0 for Cancel or 1 after publishing the
 * selection. Strings belong to the caller and are valid during the call.
 */
#ifndef DOPUS_LINUX_FILECHOOSER_H
#define DOPUS_LINUX_FILECHOOSER_H

#define AXRT_ASL_FILE_CHOOSER (TAG_USER + 0x415852)
#define AXRT_CHOOSER_PATH_MAX 255

struct AxrtFileChooser
{
	struct Window *window;
	const char *title;
	const char *okay;
	const char *cancel;
	const char *drawer;
	const char *file;
	const char *pattern;
	unsigned char flags1;
	unsigned char flags2;
	int (*select)(void *context, const char *drawer, const char *const *files, unsigned int count);
	void *context;
};

typedef int (*AxrtFileChooserHook)(const struct AxrtFileChooser *);

#endif
