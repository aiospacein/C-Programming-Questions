
#!/bin/bash

# Level 1: Project directories
i=1

for parent in */; do
    [ -d "$parent" ] || continue

    parent_name="${parent%/}"
    clean_parent=$(echo "$parent_name" | sed -E 's/^[0-9]+\) //')

    new_parent="${i}) ${clean_parent}"

    if [ "$parent_name" != "$new_parent" ]; then
        mv "$parent_name" "$new_parent"
    fi

    # Level 2: Immediate subdirectories only
    i2=1

    for child in "$new_parent"/*/; do
        [ -d "$child" ] || continue

        child_name="${child%/}"
        clean_child=$(basename "$child_name" | sed -E 's/^[0-9]+\) //')

        new_child="${i2}) ${clean_child}"

        if [ "$(basename "$child_name")" != "$new_child" ]; then
            mv "$child_name" "$(dirname "$child_name")/$new_child"
        fi

        ((i2++))
    done

    ((i++))
done

echo "Two-level numbering completed!"
