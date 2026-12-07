:
# $APPASERVER_HOME/utility/git_branch_delete.sh
# ---------------------------------------------

if [ "$#" -ne 1 ]
then
	echo "Usage: $0 branch" 1>&2
	exit 1
fi

branch=$1

cd $APPASERVER_HOME

current_branch=$(git branch | grep '^*' | column.e 1)

if [ "$current_branch" != "main" ]
then
	echo "ERROR in `basename.e $0 n`: You must be on branch main." 1>&2
	exit 1
fi

git branch -d $branch

if [ "$?" -ne 0 ]
then
	echo "$0 exiting..." 1>&2
	exit 1
fi

git push origin --delete $branch

exit 0
